#include "DEF_PowerUpItem.h"
#include "CircleCollider.h"
#include "Player.h"
#include "DEF_PowerUpEffect.h"
#include "Times.h"

namespace
{
	inline constexpr int cx_DefenceEffectRoopCount = 5;
}

DEF_PowerUpItem::DEF_PowerUpItem(const String& name,
	const Vector3& position, const Vector3& rotation, const Vector3& scale,
	const float lifetime, const float value, const float duration)
	: ItemBase(name, lifetime, position, rotation, scale), m_DEFIncrease(value), m_Duration(duration)
	, m_DurationOrg(duration), m_SoundCount(0)
{
}

DEF_PowerUpItem::~DEF_PowerUpItem()
{
}

/*
* @brief	初期化
*/
void DEF_PowerUpItem::Init(void)
{
	auto RenderComp = AddComponent<CircleComponent>(U"Circle", 0U, LayerGroup_Midground);
	RenderComp->ChangeBlendState(BlendState::Additive);
	RenderComp->ChangeColor(Palette::Blue);
	AddComponent<CircleCollider>(U"Collider", 0U,ColliderTag::Item);
}

void DEF_PowerUpItem::Update(void)
{
	if (!m_IsCollected && !m_pPlayer)
	{
		ItemBase::Update();
		return;
	}

	//m_pPlayer = Player::ThisIsMe();

	// プレイヤーが破棄されていたらポインタをクリア
	if (m_pPlayer && m_pPlayer->GetIsDestroy())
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

	if (m_Duration <= m_DurationOrg / cx_DefenceEffectRoopCount * m_SoundCount)
	{
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::DefenseUp);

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
void DEF_PowerUpItem::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
*/
void DEF_PowerUpItem::Draw(void) const
{
}

/*
* @brief	終了
*/
void DEF_PowerUpItem::Uninit(void)
{
	GameObject::Uninit();
}

void DEF_PowerUpItem::ApplyEffect(void)
{
	m_pPlayer->SetDEF(m_pPlayer->GetDEF() + m_DEFIncrease);
}

void DEF_PowerUpItem::RemoveEffect(void)
{
	if (m_pPlayer)
	{
		m_pPlayer->SetDEF(m_pPlayer->GetDEF() - m_DEFIncrease);
	}
}

void DEF_PowerUpItem::OnTriggerEnter(ColliderComponent* other)
{
	if (other->GetGameObject()->GetName() == U"Player" || !other->GetGameObject()->GetName().contains(U"Bullet"))
	{
		m_IsCollected = true;
		SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
		Transform* actorTransform = other->GetGameObject()->GetTransformPtr();
		auto effect = scene->CreateGameObject<DEF_PowerUpEffect>(actorTransform, this->GetName() + U"_DEF_PowerUpEffect", m_Duration, Point{ 4,4 }, Palette::White, GetPosition(), Vector3::Zero(), DEFAULT_EFFECT_SCALE * 1.5f);
		effect->SetRoopNum(cx_DefenceEffectRoopCount);
		m_SoundCount = cx_DefenceEffectRoopCount - 1;
	}
}

void DEF_PowerUpItem::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void DEF_PowerUpItem::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}
