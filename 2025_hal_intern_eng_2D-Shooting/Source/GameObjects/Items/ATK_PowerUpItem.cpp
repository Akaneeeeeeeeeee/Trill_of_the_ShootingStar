#include "ATK_PowerUpItem.h"
#include "CircleCollider.h"
#include "Player.h"
#include "ATK_PowerUpEffect.h"
#include "Times.h"

namespace
{
	inline constexpr Vector3 cx_EffectPosYOffset = Vector3(0.0f, -50.0f, 0.0f);
	inline constexpr int cx_AttackEffectRoopCount = 5;
}

ATK_PowerUpItem::ATK_PowerUpItem(const String& name,
	const Vector3& position, const Vector3& rotation, const Vector3& scale,
	const float lifetime, const float value, const float duration)
	: ItemBase(name, lifetime, position, rotation, scale), m_ATKIncrease(value), m_Duration(duration)
	, m_DurationOrg(duration), m_SoundCount(0)
{
}

ATK_PowerUpItem::~ATK_PowerUpItem()
{
}

/*
* @brief	初期化
*/
void ATK_PowerUpItem::Init(void)
{
	auto RenderComp = AddComponent<CircleComponent>(U"Circle", 0U, LayerGroup_Midground);
	RenderComp->ChangeBlendState(BlendState::Additive);
	RenderComp->ChangeColor(Palette::Red);
	AddComponent<CircleCollider>(U"Collider", 0U,ColliderTag::Item);
}


void ATK_PowerUpItem::Update(void)
{
	// 取得されてなければ移動して制限時間で削除
	if (!m_IsCollected && !m_pPlayer)
	{
		ItemBase::Update();
		return;
	}

	// プレイヤーが破棄されていたらポインタをクリア
	if (m_pPlayer->GetIsDestroy())
	{
		m_pPlayer = nullptr;
	}

	if (!m_IsEffected)
	{
		RemoveComponent(U"Circle");
		RemoveComponent(U"Collider");
		ApplyEffect();
		m_IsEffected = true;
	}

	m_Duration -= static_cast<float>(Times::DeltaTime());

	if (m_Duration <= m_DurationOrg / cx_AttackEffectRoopCount * m_SoundCount)
	{
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::PowerUp);

		m_SoundCount--;
	}

	if (m_Duration <= 0.f)
	{
		RemoveEffect();
		Destroy();
	}
}

/*
* @brief	更新(後)
*/
void ATK_PowerUpItem::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
*/
void ATK_PowerUpItem::Draw(void) const
{
}

/*
* @brief	終了
*/
void ATK_PowerUpItem::Uninit(void)
{
	GameObject::Uninit();
}

void ATK_PowerUpItem::ApplyEffect(void)
{
	m_pPlayer->SetATK(m_pPlayer->GetATK() + m_ATKIncrease);
}

void ATK_PowerUpItem::RemoveEffect(void)
{
	m_pPlayer->SetATK(m_pPlayer->GetATK() - m_ATKIncrease);
}

void ATK_PowerUpItem::OnTriggerEnter(ColliderComponent* other)
{
	if (other->GetGameObject()->GetName() == U"Player" || !other->GetGameObject()->GetName().contains(U"Bullet"))
	{
		m_IsCollected = true;
		SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
		Transform* actorTransform = other->GetGameObject()->GetTransformPtr();
		auto effect = scene->CreateGameObject<ATK_PowerUpEffect>(actorTransform, this->GetName() + U"_ATK_PowerUpEffect", m_Duration, Point{ 6,6 }, Palette::White, cx_EffectPosYOffset, Vector3::Zero(), DEFAULT_EFFECT_SCALE * 1.5f);
		effect->SetRoopNum(cx_AttackEffectRoopCount);
		m_SoundCount = cx_AttackEffectRoopCount - 1;
	}
}

void ATK_PowerUpItem::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void ATK_PowerUpItem::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}
