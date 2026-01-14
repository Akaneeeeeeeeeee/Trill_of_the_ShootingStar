/*+===================================================================
	File: CircleCollider.cpp
	Summary: 円の当たり判定コンポーネント
	Author: 青木雄一郎
	Date: 2025/10/07
===================================================================+*/

// ===========================
//  include
// ===========================
#include "ColliderComponent.h"
#include "CircleCollider.h"
#include "GameObject.h"
#include "Camera.h"

CircleCollider::CircleCollider(uint layer, ColliderTag In_Tag)
	: ColliderComponent(layer,In_Tag), m_RadiusRate(1.0f)
{
	m_Type = ColliderType::Circle;
	m_Tag = In_Tag;
}

void CircleCollider::Awake()
{
}

void CircleCollider::OnDrawGizmos() const
{
	const Float2 POS = m_GameObject->GetPosition2D() + m_GameObject->GetShakeValue();
	const float SCALE = m_GameObject->GetRadius() * m_RadiusRate;
	const auto TRANSFORMER = Camera::Main().CreateTransformer();

	// ワイヤーフレームの円を描画
	Circle(POS, SCALE).drawFrame(m_WireFrameInnerThickness, m_WireFrameOuterThickness, m_WireFrameColor);
}

String CircleCollider::Name() const
{
	return U"CircleCollider";
}

bool CircleCollider::CheckOverlapRect(_In_ const Rect& In_Rect)
{
	const float RADIUS = m_GameObject->GetRadius() * m_RadiusRate;

	auto Pos = this->GetGameObject()->GetPosition2D();
	float rx = static_cast<float>(In_Rect.leftX());
	float ry = static_cast<float>(In_Rect.topY());
	float w = static_cast<float>(In_Rect.w);
	float h = static_cast<float>(In_Rect.h);

	// 円から一番近い単形の点を求める
	float cx = Pos.x;
	float cy = Pos.y;
	float ClosestX = std::clamp(cx, rx, rx + w);
	float ClosestY = std::clamp(cy, ry, ry + h);

	float dx = cx - ClosestX;
	float dy = cy - ClosestY;
	float DistanceSq = dx * dx + dy * dy;

	return DistanceSq <= (RADIUS * RADIUS);
}

bool CircleCollider::IsHitCollisionCircle(_In_ ColliderComponent* In_Other)
{
	CircleCollider* Other = dynamic_cast<CircleCollider*>(In_Other);

	if (!Other)
		return false;

	// 円同士の当たり判定
	float MyRadius = this->m_GameObject->GetRadius() * m_RadiusRate;
	float OtherRadius = Other->m_GameObject->GetRadius() * Other->GetRadiusRate();

	float Distance = (this->GetGameObject()->GetPosition() - Other->GetGameObject()->GetPosition()).length();

	return Distance <= (MyRadius + OtherRadius);
}

