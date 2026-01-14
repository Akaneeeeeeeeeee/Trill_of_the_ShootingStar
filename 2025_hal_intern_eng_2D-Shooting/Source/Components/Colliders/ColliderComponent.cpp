/*+===================================================================
	File: ColliderComponent.h
	Summary: 当たり判定コンポーネント
	Author: 青木雄一郎
	Date: 2025/10/07
===================================================================+*/
#include "ColliderComponent.h"
#include "GameObject.h"
#include "ColliderManager.h"

// ===========================
//  定数
// ===========================
namespace
{
	inline constexpr ColorF cx_HitColor(0.0f, 1.0f, 0.0f, 1.0f); // 当たっているときの色
	inline constexpr ColorF cx_NormalColor = Palette::Red; // 通常時の色
	inline constexpr ColorF cx_StayColor(1.0f, 1.0f, 0.0f, 1.0f); // 当たっている間の色
	inline constexpr ColorF cx_ExitColor(0.0f, 0.0f, 1.0f, 1.0f); // 離れたときの色

	inline constexpr float cx_HitInnerThickness = 3.0f; // 当たった瞬間の内側の太さ
	inline constexpr float cx_HitOuterThickness = 0.0f; // 当たった瞬間の外側の太さ

	inline constexpr float cx_NormalInnerThickness = 1.0f; // 通常時の内側の太さ
	inline constexpr float cx_NormalOuterThickness = 0.0f; // 通常時の外側の太さ
}

ColliderComponent::ColliderComponent(uint layer,ColliderTag In_Tag)
	: Component(layer), m_WireFrameColor(Palette::Red), m_WireFrameInnerThickness(1.0f), m_WireFrameOuterThickness(0.0f)
	, m_Type(ColliderType::None), m_Tag(ColliderTag::None)
{
	m_Tag = In_Tag;
}

void ColliderComponent::Start()
{
	ColliderManager::GetInstance().AddColliderComponent(this); // 当たり判定管理クラスに自身を登録
}

void ColliderComponent::Update()
{
	// ワイヤーフレームの色と太さを通常時に戻す
#ifdef _DEBUG
	this->SetWireFrameColor(cx_NormalColor);
	this->SetWireFrameInnerThickness(cx_NormalInnerThickness);
	this->SetWireFrameOuterThickness(cx_NormalOuterThickness);
#endif
}

void ColliderComponent::Exit()
{
	ColliderManager::GetInstance().RemoveColliderComponent(this); // 当たり判定管理クラスから自身を削除
}

bool ColliderComponent::CheckCollision(_In_ ColliderComponent* In_Other)
{
	// nullptrチェック
	if (!In_Other)
		return false;


	// 相手の当たり判定の形状によって処理を分岐
	switch (In_Other->m_Type)
	{
	case ColliderType::Circle:
		// 自身と円形当たり判定の衝突判定
		return this->IsHitCollisionCircle(In_Other);
	default:
		return false;
	}
}

void ColliderComponent::CallBackEnter(_In_ ColliderComponent* In_Other)
{
	m_GameObject->OnTriggerEnter(In_Other);

#ifdef _DEBUG
	// デバッグビルド時は当たっているときの色と太さに変更
	this->SetWireFrameColor(cx_HitColor);
	this->SetWireFrameInnerThickness(cx_HitInnerThickness);
	this->SetWireFrameOuterThickness(cx_HitOuterThickness);
#endif
}

void ColliderComponent::CallBackStay(_In_ ColliderComponent* In_Other)
{
	m_GameObject->OnTriggerStay(In_Other);

#ifdef _DEBUG
	this->SetWireFrameColor(cx_StayColor);
	this->SetWireFrameInnerThickness(cx_HitInnerThickness);
	this->SetWireFrameOuterThickness(cx_HitOuterThickness);
#endif
}

void ColliderComponent::CallBackExit(_In_ ColliderComponent* In_Other)
{
	m_GameObject->OnTriggerExit(In_Other);

#ifdef _DEBUG
	this->SetWireFrameColor(cx_ExitColor);
	this->SetWireFrameInnerThickness(cx_HitInnerThickness);
	this->SetWireFrameOuterThickness(cx_HitOuterThickness);
#endif
}
