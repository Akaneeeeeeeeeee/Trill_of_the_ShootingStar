#include "Bullet.h"
#include "CircleComponent.h"
#include "CircleCollider.h"
#include "Times.h"
#include "RectComponent.h"

Bullet::Bullet(const String& name,
	const Vector3D<float>& direction,
	const float damage,
	const float bulletspeed,
	const Vector3D<float>& position, const Vector3D<float>& rotation, const Vector3D<float>& scale,
	const float lifetime, const bool IsActive)
	: GameObject(name, position, rotation, scale, IsActive)
	, m_Direction(direction)
	, m_Damage(damage)
	, m_Speed(bulletspeed)
	, m_LifeTime(lifetime)
	, m_CircleCollider(nullptr)
{
}

Bullet::~Bullet()
{
}

/*
* @brief	初期化
*/
void Bullet::Init()
{
	// 描画コンポーネントの追加
	this->AddComponent<CircleComponent>(String(this->m_Name + U"_CircleComponent"));
	SetScale(Vector3D<float>(10.0f, 10.0f, 1.0f));
	m_CircleCollider = this->AddComponent<CircleCollider>(String(this->m_Name + U"_CircleCollider"), 0U, ColliderTag::None);
}

void Bullet::Update()
{
	// 生存時間を減少
	m_LifeTime -= static_cast<float>(Times::DeltaTime());
	if (m_LifeTime <= 0.0f)
	{
		m_IsDestroy = true;
	}

	// 移動
	this->Move();

	if (this->GetPosition().x < -WIDTH_HALF - this->GetScale().x / 2 || this->GetPosition().x > WIDTH_HALF + this->GetScale().x / 2 ||
		this->GetPosition().y < -HEIGHT_HALF - this->GetScale().y / 2 || this->GetPosition().y > HEIGHT_HALF + this->GetScale().y / 2)
	{
		// レーザー用
		if (RectComponent* rect = GetComponent<RectComponent>(U"Rect"))
		{
			RemoveComponent(U"Rect");
		}
		m_IsDestroy = true;
	}

	GameObject::Update();
}

void Bullet::LateUpdate()
{
	GameObject::LateUpdate();
}

void Bullet::Draw() const
{
}

void Bullet::Uninit()
{
	GameObject::Uninit();
}

void Bullet::Move()
{
	double deltatime = Times::DeltaTime();
	if (m_Direction.x != 0.0f || m_Direction.y != 0.0f)
	{
		// 移動方向の正規化
		m_Direction.normalize();
		// 移動
		Vector3 pos = this->GetPosition();
		// 速度とデルタタイムを考慮して移動
		SetPosition(pos + m_Direction * m_Speed * static_cast<float>(deltatime));
	}
}

void Bullet::OnTriggerEnter(ColliderComponent* other)
{
	// 発射元が同陣営の弾には当たらないようにする
	// "_Bullet" の前までをオーナータグとする
	auto getOwnerTag = [](const String& name)
		{
			size_t tagpos = name.indexOf(U"_Bullet");
			String base = (tagpos != String::npos) ? name.substr(0, tagpos) : name;
			return base;
		};

	String otherOwner = getOwnerTag(other->GetGameObject()->GetName());

	BulletTag thisTag = this->GetBulletTag();
	BulletTag otherTag = BulletTag_Player; // デフォルト値
	if(Bullet* obj = dynamic_cast<Bullet*>(other->GetGameObject()))
	{
		otherTag = obj->GetBulletTag();
	}
	else
	{
		// 弾以外の場合はオーナータグから判定
		if (otherOwner.contains(U"Player"))
			otherTag = BulletTag_Player;
		else if (otherOwner.contains(U"Enemy"))
			otherTag = BulletTag_Enemy;
	}


	// アイテムは無視
	if (otherOwner.contains(U"Item")) { return; }

	// 同じ陣営同士は無視
	if ((thisTag == otherTag)) { return; }

	if (RectComponent* rect = GetComponent<RectComponent>(U"Rect"))
	{
		RemoveComponent(U"Rect");
	}
	m_IsDestroy = true;
}

void Bullet::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void Bullet::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}

void Bullet::SetColor(const ColorF& color)
{
	auto circleComp = this->GetComponent<CircleComponent>(String(this->m_Name + U"_CircleComponent"));
	if (circleComp)
	{
		circleComp->ChangeColor(color);
	}
}

void Bullet::InitBulletTag(const BulletTag tag)
{
	m_BulletTag = tag;
	if(m_BulletTag == BulletTag_Player)
		m_CircleCollider->SetTag(ColliderTag::PlayerBullet);
	else if (m_BulletTag == BulletTag_Enemy)
		m_CircleCollider->SetTag(ColliderTag::EnemyBullet);
}
