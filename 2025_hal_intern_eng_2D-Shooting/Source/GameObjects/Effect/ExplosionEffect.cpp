#include "ExplosionEffect.h"
#include "RectComponent.h"

ExplosionEffect::ExplosionEffect(
		const String& name,
		const float lifetime,
		const Point splitnum,
		const ColorF& color,
		const Vector3D<float>& position,
		const Vector3D<float>& rotation,
		const Vector3D<float>& scale)
	: EffectBase(name, lifetime, splitnum, color, position, rotation, scale, std::make_unique<CBuffer<Float4>>(10U, Float4::Zero()))
{
	m_RectComponent = this->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Particle, TextureKey(U"Particles/explode.png"));
	m_RectComponent->ChangeBlendState(BlendState::Additive);
	m_RectComponent->ChangeShader(U"ChangeUV");
	m_RectComponent->GetGameObject()->SetCallCBufferFunc([this]() { this->SendScopedCBuffer(); });
	m_FrameSpeed = 2.5f;
}


ExplosionEffect::~ExplosionEffect()
{
}


void ExplosionEffect::Init(void)
{
	EffectBase::Init();
}

void ExplosionEffect::Update(void)
{
	EffectBase::Update();
}


void ExplosionEffect::LateUpdate(void)
{
}

void ExplosionEffect::Draw(void) const
{
}

void ExplosionEffect::Uninit(void)
{
	GameObject::Uninit();
}

void ExplosionEffect::SendScopedCBuffer() const
{
	const Vec2 uvSize = Vec2(1.0f / m_SplitNum.x, 1.0f / m_SplitNum.y);
	const Vec2 minUV = uvSize * m_UVpos;
	const Vec2 maxUV = minUV + uvSize;

	m_CBuffer->Update(Float4(maxUV, minUV));
	m_CBuffer->SendPS();
}
