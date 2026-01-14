#include "Obstacle.h"
#include "CircleCollider.h"
#include "RectComponent.h"
#include "Times.h"

Obstacle::Obstacle(const String& name,
	const EnemyBase::MoveType movetype,
	const float speed,
	const float damage,
	const Vector3& position,
	const Vector3& rotation,
	const Vector3& scale,
	const Vector3& direction)
	: GameObject(name, position, rotation, scale),
	m_MoveType(movetype),
	m_Damage(damage),
	m_Direction(direction),
	m_Speed(speed)
{
	AddComponent<RectComponent>(m_Name + U"Rect", 100U, LayerGroup_Midground, TextureKey(U"Objects/Enemies/obstacle.png"));
	AddComponent<CircleCollider>(m_Name + U"CircleCollider", 0U,ColliderTag::Obstacle);
}

Obstacle::~Obstacle()
{
}


void Obstacle::Init(void)
{
	m_Direction = Vector3::Left();
	GameObject::Init();
}

void Obstacle::Update(void)
{
	m_Direction.normalize();
	// 一旦直線移動
	m_Transform.SetPosition(m_Transform.GetPosition() + m_Direction * m_Speed * static_cast<float>(Times::DeltaTime()));

	// 画面外チェック
	if (this->GetPosition().x < -WIDTH_HALF - this->GetScale().x / 2 ||
		this->GetPosition().y < -HEIGHT_HALF - this->GetScale().y / 2 || this->GetPosition().y > HEIGHT_HALF + this->GetScale().y / 2)
	{
		m_IsDestroy = true;
	}
	GameObject::Update();
}

void Obstacle::Uninit(void)
{
	GameObject::Uninit();
}

void Obstacle::OnTriggerEnter(ColliderComponent* other)
{
	(void)other;
}
