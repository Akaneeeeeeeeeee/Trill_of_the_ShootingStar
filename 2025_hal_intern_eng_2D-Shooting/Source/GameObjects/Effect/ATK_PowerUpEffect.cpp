#include "ATK_PowerUpEffect.h"
#include "RectComponent.h"

ATK_PowerUpEffect::ATK_PowerUpEffect(
	Transform* transform,
	const String& name,
	const float lifetime,
	const Point splitnum,
	const ColorF& color,
	const Vector3D<float>& PosOffset,
	const Vector3D<float>& rotation,
	const Vector3D<float>& scale)
	: EffectBase(name, lifetime, splitnum, color, transform->GetPosition(), rotation, scale, std::make_unique<CBuffer<Float4>>(10U, Float4::Zero()))
	, m_ParentTransform(transform), m_PosOffset(PosOffset)
{
	m_RectComponent = this->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Particle, TextureKey(U"Particles/power_up.png"));
	m_RectComponent->ChangeShader(U"ChangeUV");
	m_RectComponent->ChangeBlendState(BlendState::Additive);
	m_RectComponent->GetGameObject()->SetCallCBufferFunc([this]() { this->SendScopedCBuffer(); });
	m_FrameSpeed = 2.f;
}

ATK_PowerUpEffect::~ATK_PowerUpEffect()
{
}


void ATK_PowerUpEffect::Init(void)
{
	EffectBase::Init();
}

void ATK_PowerUpEffect::Update(void)
{
	// 親のTransformに追従
	this->m_Transform.SetPosition(m_ParentTransform->GetPosition() + m_PosOffset);
	EffectBase::Update();
}


void ATK_PowerUpEffect::LateUpdate(void)
{
}

void ATK_PowerUpEffect::Draw(void) const
{
}

void ATK_PowerUpEffect::Uninit(void)
{
	GameObject::Uninit();
}

void ATK_PowerUpEffect::SendScopedCBuffer() const
{
	const Vec2 uvSize = Vec2(1.0f / m_SplitNum.x, 1.0f / m_SplitNum.y);
	const Vec2 minUV = uvSize * m_UVpos;
	const Vec2 maxUV = minUV + uvSize;

	m_CBuffer->Update(Float4(maxUV, minUV));
	m_CBuffer->SendPS();
}
