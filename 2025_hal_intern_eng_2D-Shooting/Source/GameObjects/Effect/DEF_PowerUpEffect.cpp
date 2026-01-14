#include "DEF_PowerUpEffect.h"
#include "RectComponent.h"

DEF_PowerUpEffect::DEF_PowerUpEffect(
	Transform* transform,
	const String& name,
	const float lifetime,
	const Point splitnum,
	const ColorF& color,
	const Vector3D<float>& position,
	const Vector3D<float>& rotation,
	const Vector3D<float>& scale)
	: EffectBase(name, lifetime, splitnum, color, position, rotation, scale, std::make_unique<CBuffer<Float4>>(10U, Float4::Zero()))
	, m_ParentTransform(transform)
{
	m_RectComponent = this->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Particle, TextureKey(U"Particles/shield.png"));
	m_RectComponent->ChangeShader(U"ChangeUV");
	m_RectComponent->ChangeBlendState(BlendState::Additive);
	m_RectComponent->GetGameObject()->SetCallCBufferFunc([this]() { this->SendScopedCBuffer(); });
	m_FrameSpeed = 10.0f;
}

DEF_PowerUpEffect::~DEF_PowerUpEffect()
{
}


void DEF_PowerUpEffect::Init(void)
{
	EffectBase::Init();
}

void DEF_PowerUpEffect::Update(void)
{
	// 親のTransformに追従
	this->m_Transform.SetPosition(m_ParentTransform->GetPosition());
	EffectBase::Update();
}


void DEF_PowerUpEffect::LateUpdate(void)
{
}

void DEF_PowerUpEffect::Draw(void) const
{
}

void DEF_PowerUpEffect::Uninit(void)
{
	GameObject::Uninit();
}

void DEF_PowerUpEffect::SendScopedCBuffer() const
{
	const Vec2 uvSize = Vec2(1.0f / m_SplitNum.x, 1.0f / m_SplitNum.y);
	const Vec2 minUV = uvSize * m_UVpos;
	const Vec2 maxUV = minUV + uvSize;

	m_CBuffer->Update(Float4(maxUV, minUV));
	m_CBuffer->SendPS();
}
