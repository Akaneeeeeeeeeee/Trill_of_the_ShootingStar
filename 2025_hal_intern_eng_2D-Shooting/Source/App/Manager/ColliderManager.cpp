/*+===================================================================
	File: ColliderManager.h
	Summary: 当たり判定管理クラス
	Author: 青木雄一郎
	Date: 2025/10/07
===================================================================+*/
#include "ColliderManager.h"
#include "ColliderComponent.h"
#include "GameObject.h"
#include "DebugTool/DebugInfo.h"
#include <Windows.h>

void ColliderManager::CheckAllCollisions()
{
	LARGE_INTEGER freq, t0, t1;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&t0);

	// リストの中に nullptr があれば削除
	NullptrRemove();

	// 4分木の作成
	MakeQuadTree();

	// 衝突ペアリストの作成
	MakePairList();

	// 衝突ペアリストのチェック
	CheckcollisionPair();

	QueryPerformanceCounter(&t1);
	double elapsedSec = double(t1.QuadPart - t0.QuadPart) / double(freq.QuadPart);
	DebugInfo::SetCollisionDetecProcessTime(elapsedSec);
}

void ColliderManager::AddColliderComponent(_In_ ColliderComponent* In_Component)
{
	// nullptrチェック
	if (!In_Component)
		return;
	// 競合チェック
	auto itr = std::find(m_AllColliderList.begin(), m_AllColliderList.end(), In_Component);
	// 既に登録されている場合は追加しない
	if (itr != m_AllColliderList.end())
		return;

	// リストに追加
	m_AllColliderList.push_back(In_Component);
}

void ColliderManager::RemoveColliderComponent(_In_ ColliderComponent* In_Component)
{
	if(!In_Component)
		return;
	// リストから削除
	m_AllColliderList.remove(In_Component);
	// 4分木から削除
	for (auto& itr : m_QuadTreeList)
		itr.remove(In_Component);
	// 衝突ペアリストから削除
	for(auto itr = m_CollisionPairList.begin(); itr != m_CollisionPairList.end(); )
	{
		if (itr->first == In_Component || itr->second == In_Component)
			itr = m_CollisionPairList.erase(itr);
		else
			++itr;
	}
}

void ColliderManager::RemoveAll()
{
	m_AllColliderList.clear();
	for (auto& itr : m_QuadTreeList)
		itr.clear();
	m_CollisionPairList.clear();
}

ColliderManager::ColliderManager()
	: m_ColliderTagMasks{}
{
	m_AllColliderList.clear();
	for (auto& itr : m_QuadTreeList)
		itr.clear();
	m_CollisionPairList.clear();

	// 4分木のエリア設定
	// 画面全体の範囲(中心が{0,0}になるように設定)
	int32 minX = static_cast<int32>(-WIDTH_HALF);
	int32 minY = static_cast<int32>(-HEIGHT_HALF);
	int32 maxX = static_cast<int32>(WIDTH_HALF);
	int32 maxY = static_cast<int32>(HEIGHT_HALF);

	// 中心の座標
	int32 midX = (minX + maxX) / 2;
	int32 midY = (minY + maxY) / 2;

	m_QuadTreeArea[0] = Rect(minX, minY, midX - minX, midY - minY);         // 左上
	m_QuadTreeArea[1] = Rect(midX, minY, maxX - midX, midY - minY);        // 右上
	m_QuadTreeArea[2] = Rect(minX, midY, midX - minX, maxY - midY);        // 左下
	m_QuadTreeArea[3] = Rect(midX, midY, maxX - midX, maxY - midY);        // 右下

	// 当たり判定ペア用のコンテナ初期化
	m_PairSet.reserve(131072);
	m_NewList.resize(131072);

	// コライダータグのマスク初期化
	InitializeColliderTagMasks();
}

ColliderManager::~ColliderManager()
{
	m_AllColliderList.clear();
	for (auto& itr : m_QuadTreeList)
		itr.clear();
	m_CollisionPairList.clear();

	m_QuadTreeArea.fill(Rect());
}

void ColliderManager::NullptrRemove()
{
	for(auto itr = m_AllColliderList.begin(); itr != m_AllColliderList.end(); )
	{
		if (*itr == nullptr)
			itr = m_AllColliderList.erase(itr);
		else
			++itr;
	}
}

void ColliderManager::MakeQuadTree()
{
	// 4分木のリストをクリア
	for (auto& itr : m_QuadTreeList)
		itr.clear();

	// 4分木に振り分け
	for (auto& itr : m_AllColliderList)
	{
		// nullptrチェックとアクティブチェック
		if (!itr || !itr->IsActive())
			continue;

		// componentがアタッチされているゲームオブジェクトのnullptrチェック
		if (!itr->GetGameObject())
			continue;

		// 4分木のエリアと重なっているかチェック
		for (int i = 0; i < 4; ++i)
		{
			if(itr->CheckOverlapRect(m_QuadTreeArea[i]) == false)
				continue;
			// 重なっている場合は4分木のリストに追加
			m_QuadTreeList[i].push_back(itr);
		}
	}
}

void ColliderManager::MakePairList()
{
	// PairSet を作る（unordered_set で重複排除）
	for (const auto& list : m_QuadTreeList)
	{
		for (auto itr1 = list.begin(); itr1 != list.end(); ++itr1)
		{
			for (auto itr2 = std::next(itr1); itr2 != list.end(); ++itr2)
			{
				if(CheckColliderTag((*itr1)->m_Tag, (*itr2)->m_Tag) == false)
					continue;

				PairKey key(*itr1, *itr2);
				m_PairSet.insert(key); // 重複は自動で無視
			}
		}
	}

	// 2) 既存ペアを map にして高速検索可能にする
	std::unordered_map<PairKey, CollisionPair, PairKeyHash> ExistingMap;
	ExistingMap.reserve(m_CollisionPairList.size() * 2 + 1);
	for (const auto& p : m_CollisionPairList)
	{
		PairKey k(p.first, p.second);
		ExistingMap.emplace(k, p);
	}

	// 3a: newPairSet の要素は、既存があれば状態を引き継ぎ、なければ新規追加
	for (const auto& key : m_PairSet)
	{
		auto it = ExistingMap.find(key);
		if (it != ExistingMap.end())
		{
			CollisionPair cp = it->second;
			m_NewList.emplace_back(std::move(cp));
		}
		else
		{
			CollisionPair cp;
			cp.first = key.a;
			cp.second = key.b;
			cp.IsCollision = false;
			cp.IsCollisionPrev = false;
			m_NewList.emplace_back(std::move(cp));
		}
	}

	// 4) 交換して完了
	m_CollisionPairList.splice(m_CollisionPairList.begin(), m_NewList);

	// 初期化
	m_PairSet.clear();
	m_NewList.clear();
}

void ColliderManager::CheckcollisionPair()
{
	for (auto& itr : m_CollisionPairList)
	{
		// nullptrチェックとアクティブチェック
		if (!itr.first || !itr.second || !itr.first->IsActive() || !itr.second->IsActive())
			continue;
		// 衝突チェック
		itr.IsCollision = itr.first->CheckCollision(itr.second);
		// 衝突状態の変化を検出してコールバックを呼び出す
		if (itr.IsCollision && !itr.IsCollisionPrev)
		{
			// 衝突開始
			itr.first->CallBackEnter(itr.second);
			itr.second->CallBackEnter(itr.first);
		}
		else if (itr.IsCollision && itr.IsCollisionPrev)
		{
			// 衝突継続
			itr.first->CallBackStay(itr.second);
			itr.second->CallBackStay(itr.first);
		}
		else if (!itr.IsCollision && itr.IsCollisionPrev)
		{
			// 衝突終了
			itr.first->CallBackExit(itr.second);
			itr.second->CallBackExit(itr.first);
		}
		// 前回の衝突状態を更新
		itr.IsCollisionPrev = itr.IsCollision;
	}

	// 衝突していないペアをリストから削除
	for(auto itr = m_CollisionPairList.begin(); itr != m_CollisionPairList.end(); )
	{
		if (!itr->IsCollision && !itr->IsCollisionPrev)
			itr = m_CollisionPairList.erase(itr);
		else
			++itr;
	}
}

bool ColliderManager::CheckColliderTag(_In_ ColliderTag In_Tag1,_In_  ColliderTag In_Tag2) noexcept
{
	return (m_ColliderTagMasks[static_cast<int>(In_Tag1)] & (1 << static_cast<uint32_t>(In_Tag2))) != 0;
}

void ColliderManager::InitializeColliderTagMasks() noexcept
{
	for (int i = 0; i < static_cast<int>(ColliderTag::MAX); ++i)
	{
		switch (static_cast<ColliderTag>(i))
		{
		case ColliderTag::None:
			m_ColliderTagMasks[i] = MakeMasks({}); // 何とも衝突しない
			break;
		case ColliderTag::Player:
			m_ColliderTagMasks[i] = MakeMasks({ ColliderTag::Enemy, ColliderTag::EnemyBullet, ColliderTag::Item, ColliderTag::Obstacle });
			break;
		case ColliderTag::Enemy:
			m_ColliderTagMasks[i] = MakeMasks({ ColliderTag::Player, ColliderTag::PlayerBullet });
			break;
		case ColliderTag::PlayerBullet:
			m_ColliderTagMasks[i] = MakeMasks({ ColliderTag::Enemy,ColliderTag::EnemyBullet, ColliderTag::Obstacle });
			break;
		case ColliderTag::EnemyBullet:
			m_ColliderTagMasks[i] = MakeMasks({ ColliderTag::Player, ColliderTag::PlayerBullet });
			break;
		case ColliderTag::Item:
			m_ColliderTagMasks[i] = MakeMasks({ ColliderTag::Player });
			break;
		case ColliderTag::Obstacle:
			m_ColliderTagMasks[i] = MakeMasks({ ColliderTag::Player, ColliderTag::PlayerBullet });
			break;
		}
	}
}

uint32_t ColliderManager::MakeMasks(_In_ std::initializer_list<ColliderTag> In_List) noexcept
{
	uint32_t ReturnMask = 0;
	for (auto itr : In_List)
		ReturnMask |= (1 << static_cast<uint32_t>(itr));

	return ReturnMask;
}
