/*+===================================================================
	File: ColliderManager.h
	Summary: 当たり判定管理クラス
	Author: 青木雄一郎
	Date: 2025/10/07
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "Singleton.h"
#include "ColliderComponent.h"


class ColliderManager : public Singleton<ColliderManager>
{
	friend class Singleton<ColliderManager>;
public:

	/// @brief すべての衝突を検査します。
	void CheckAllCollisions();

	/// @brief 指定された ColliderComponent を追加します。
	/// @param In_Component 追加する ColliderComponent へのポインタ。
	void AddColliderComponent(_In_ ColliderComponent* In_Component);    // 当たり判定コンポーネントの追加

	/// @brief 指定されたColliderComponentを削除します。
	/// @param In_Component 削除する対象のColliderComponentへのポインタ。
	void RemoveColliderComponent(_In_ ColliderComponent* In_Component); // 当たり判定コンポーネントの削除

	/// @brief すべての要素を削除します。
	void RemoveAll();

private:
	// ヘルパーキー（順序を正規化して扱う）
	struct PairKey {
		ColliderComponent* a;
		ColliderComponent* b;
		PairKey(ColliderComponent* x, ColliderComponent* y) {
			if (x < y) { a = x; b = y; }
			else { a = y; b = x; }
		}
		bool operator==(PairKey const& o) const { return a == o.a && b == o.b; }
	};

	struct PairKeyHash {
		size_t operator()(PairKey const& k) const noexcept {
			// pointer を uintptr_t に変換してハッシュ合成
			auto ha = std::hash<uintptr_t>()(reinterpret_cast<uintptr_t>(k.a));
			auto hb = std::hash<uintptr_t>()(reinterpret_cast<uintptr_t>(k.b));
			// simple combine
			return ha ^ (hb + 0x9e3779b97f4a7c15ULL + (ha << 6) + (ha >> 2));
		}
	};

	struct CollisionPair
	{
		ColliderComponent* first;
		ColliderComponent* second;
		bool IsCollision;
		bool IsCollisionPrev;
	};

	ColliderManager();
	virtual ~ColliderManager();

	/// @brief リストの中に nullptr があれば削除します。
	void NullptrRemove();

	/// @brief クッソ雑な4分木を作成します。
	void MakeQuadTree();

	/// @brief 4分木ごとにペアを作成します。
	void MakePairList();

	/// @brief 衝突ペアリストのチェックを行います。
	void CheckcollisionPair();

	bool CheckColliderTag(_In_ ColliderTag In_Tag1, _In_ ColliderTag In_Tag2) noexcept;

	void InitializeColliderTagMasks() noexcept;

	uint32_t MakeMasks(_In_ std::initializer_list<ColliderTag> In_List) noexcept;

private:
	std::list<ColliderComponent*> m_AllColliderList; // 登録されている当たり判定コンポーネントのリスト
	std::array<std::list<ColliderComponent*>,4> m_QuadTreeList; // 4分木のリスト

	std::array<Rect,4> m_QuadTreeArea; // 4分木のエリア
	std::list<CollisionPair> m_CollisionPairList; // 衝突ペアのリスト

	std::unordered_set<PairKey, PairKeyHash> m_PairSet;
	std::list<CollisionPair> m_NewList;

	uint32_t m_ColliderTagMasks[static_cast<int>(ColliderTag::MAX)]; // コライダータグのマスク
};
