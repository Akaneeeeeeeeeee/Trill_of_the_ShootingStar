/*+===================================================================
	File: BulletPoolObj.cpp
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/21
===================================================================+*/

// ===========================
//  include
// ===========================
#include "BulletPoolObj.h"
#include "SceneController.h"
#include "Bullet/Bullet.h"

// ===========================
//  定数定義
// ===========================
namespace
{
	inline constexpr int cx_PoolSize = 1000;
	inline constexpr Float3 cx_StandbyPos = Float3(SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f);
}

BulletPoolObj::BulletPoolObj(const String& name)
	: GameObject(name)
{
}

BulletPoolObj::~BulletPoolObj()
{
}

void BulletPoolObj::Init()
{
	auto Scene = SceneController::GetInstance().GetCurrentScene();

	if (!Scene)
		return;
	std::list<AsyncObj*> m_AsyncObjList;
	// 非同期で弾オブジェクトを生成
	for (int i = 0; i < cx_PoolSize; ++i)
	{
		auto asyncObj = Scene->CreateGameObjectAsync<Bullet>(U"Bullet_" + ToString(i), Vector3D<float>::Zero(),
			0.0f, 0.0f, cx_StandbyPos,Vector3(0.0f,0.0f,0.0f), Vector3(0.0f, 0.0f, 0.0f),5.0f,false);
		m_AsyncObjList.push_back(asyncObj);
	}
	// 非同期生成が完了するまで待機してからプールに追加
	for (auto& asyncObj : m_AsyncObjList)
	{
		Bullet* bullet = dynamic_cast<Bullet*>(asyncObj->Get());
		if (bullet)
		{
			m_BulletPool.push_back(bullet);
		}
	}
	m_AsyncObjList.clear();
}

void BulletPoolObj::LateUpdate()
{
	for (auto& itr : m_BulletPool)
	{
		if (itr->GetIsDestroy())
		{
			itr->m_IsDestroy = false;
			itr->m_IsActive = false;
			itr->SetPosition(cx_StandbyPos);
		}
	}
}

void BulletPoolObj::Destroy()
{
	GameObject::Destroy();
	for (auto& itr : m_BulletPool)
	{
		if (itr)
			itr->Destroy();
	}
	m_BulletPool.clear();
}

void BulletPoolObj::Uninit()
{
	GameObject::Uninit();
}

void BulletPoolObj::AllUnActive()
{
	for (auto& itr : m_BulletPool)
	{
		itr->m_IsActive = false;
		itr->SetPosition(cx_StandbyPos);
	}
}

Bullet* BulletPoolObj::GetBulletFromPool()
{
	for(auto& itr : m_BulletPool)
	{
		if (!itr->GetIsActive())
		{
			itr->m_IsActive = true;
			return itr;
		}
	}
	return nullptr;
}
