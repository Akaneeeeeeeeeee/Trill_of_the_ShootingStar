#include "LifeStock_RecoveryItem.h"
#include "ColliderComponent.h"
#include "CircleCollider.h"
#include "Player.h"
#include "LifeStock_RecoveryEffect.h"

LifeStock_RecoveryItem::LifeStock_RecoveryItem(const String& name,
	const Vector3& position, const Vector3& rotaion, const Vector3& scale,
	const float lifeTime,int restockvalue)
	: ItemBase(name, lifeTime, position, rotaion, scale), m_ReStockValue(restockvalue)
{
}

LifeStock_RecoveryItem::~LifeStock_RecoveryItem()
{
}

/*
* @brief	初期化
*/
void LifeStock_RecoveryItem::Init(void)
{
	auto RenderComp = AddComponent<CircleComponent>(U"Circle", 0U, LayerGroup_Midground);
	RenderComp->ChangeBlendState(BlendState::Additive);
	RenderComp->ChangeColor(Palette::Green);
	AddComponent<CircleCollider>(U"Collider", 0U, ColliderTag::Item);
}


void LifeStock_RecoveryItem::Update(void)
{
	ItemBase::Update();
	if (m_IsCollected && m_pPlayer)
	{
		ApplyEffect();
		Destroy();
	}
}
/*
* @brief	更新(後)
*/
void LifeStock_RecoveryItem::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
*/
void LifeStock_RecoveryItem::Draw(void) const
{
}

/*
* @brief	終了
*/
void LifeStock_RecoveryItem::Uninit(void)
{
	GameObject::Uninit();
}

void LifeStock_RecoveryItem::ApplyEffect(void)
{
	m_pPlayer->AddLifeStock(m_ReStockValue);
	SoundManager::GetInstance().PlayOneShot(SoundName::SE::LifeUp);
	m_pPlayer->ChangePlayerColor(Palette::Yellow);
}

void LifeStock_RecoveryItem::OnTriggerEnter(ColliderComponent* other)
{
	if (other->GetGameObject()->GetName() == U"Player" || !other->GetGameObject()->GetName().contains(U"Bullet"))
	{
		m_IsCollected = true;
		SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
		Transform* actorTransform = other->GetGameObject()->GetTransformPtr();
		scene->CreateGameObject<LifeStock_RecoveryEffect>(actorTransform, this->GetName() + U"_LifeStock_RecoveryEffect", 1.0f, Point{ 8,6 }, Palette::White, GetPosition(), Vector3::Zero(), DEFAULT_EFFECT_SCALE * 1.5f);
	}
}

void LifeStock_RecoveryItem::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void LifeStock_RecoveryItem::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}

