/*+===================================================================
	File: ItemBase.cpp
	Summary:
	Author: 青木雄一郎
	Date: $date$
===================================================================+*/

// ===========================
//  include
// ===========================
#include "ItemBase.h"
#include "Times.h"
#include "Actor.h"
#include "Player.h"

// ===========================
//  定数定義
// ===========================
namespace
{
}

void ItemBase::Update(void)
{
	GameObject::Update();
	// 移動
	auto NowPos = this->GetPosition2D();
	NowPos.x -= DEFAULT_ENEMY_SPEED * static_cast<float>(Times::DeltaTime());
	this->SetPosition(Float3(NowPos.x, NowPos.y, 0.0f));

	// 存在時間経過
	m_LifeTime -= static_cast<float>(Times::DeltaTime());
	if(m_LifeTime <= 0.0f)
	{
		this->Destroy();
	}
}

/*
* @brief	取得通知
* @param	In_Player - 取得したプレイヤーオブジェクトへのポインタ
* @remark	アイテムが取得されたときに呼ばれる
* @remark	取得された後の処理は各アイテム内で行う
*/
void ItemBase::SetActor(_In_ Player* In_Player)
{
	m_pPlayer = In_Player;
	m_IsCollected = true;
}


void ItemBase::Destroy(void)
{
	if (m_pPlayer) { m_pPlayer = nullptr; }
	GameObject::Destroy();
}
