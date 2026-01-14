#include "HP_RecoveryItem.h"
#include "Player.h"
#include "CircleCollider.h"
#include "CircleComponent.h"
#include "SceneController.h"
#include "HealEffect.h"

namespace
{
	inline constexpr Vector3 cx_EffectPosOffset = Vector3{ 0.0f, -50.0f, 0.0f };
}


HP_RecoveryItem::HP_RecoveryItem(const String& name,
	const Vector3& position, const Vector3& rotation, const Vector3& scale,
	const float lifetime,
	const float value)
	: ItemBase(name, lifetime, position, rotation, scale), m_HealingValue(value)
{
}

HP_RecoveryItem::~HP_RecoveryItem()
{
}

/*
* @brief	初期化
*/
void HP_RecoveryItem::Init(void)
{
	auto RenderComp = AddComponent<CircleComponent>(U"Circle", 0U, LayerGroup_Midground, TextureKey(U"Objects/Items/heal.png"));
	RenderComp->ChangeBlendState(BlendState::Additive);
	RenderComp->ChangeColor(Palette::Green);
	AddComponent<CircleCollider>(U"Collider", 0U, ColliderTag::Item);
}


void HP_RecoveryItem::Update(void)
{
	ItemBase::Update();

	if(m_IsCollected && m_pPlayer)
	{
		ApplyEffect();
		Destroy();
	}
}

/*
* @brief	更新(後)
*/
void HP_RecoveryItem::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
*/
void HP_RecoveryItem::Draw(void) const
{
}

/*
* @brief	終了
*/
void HP_RecoveryItem::Uninit(void)
{
	GameObject::Uninit();
}

void HP_RecoveryItem::ApplyEffect(void)
{
	m_pPlayer->GetHealth()->AddCurrent(m_HealingValue);
	SoundManager::GetInstance().PlayOneShot(SoundName::SE::Healing);
}

void HP_RecoveryItem::OnTriggerEnter(ColliderComponent* other)
{
	if (other->GetGameObject()->GetName() == U"Player")
	{
		// 取得されたら描画と当たり判定を無効化
		m_IsCollected = true;
		SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
		Transform* actorTransform = other->GetGameObject()->GetTransformPtr();
		scene->CreateGameObject<HealEffect>(actorTransform, this->GetName() + U"_HealEffect", 1.0f, Point{ 6,5 }, Palette::White, cx_EffectPosOffset, Vector3::Zero(), DEFAULT_EFFECT_SCALE * 1.5f);
	}
}

void HP_RecoveryItem::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void HP_RecoveryItem::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}

