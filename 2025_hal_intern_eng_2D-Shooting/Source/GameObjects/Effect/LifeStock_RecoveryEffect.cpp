#include "LifeStock_RecoveryEffect.h"
#include "RectComponent.h"

namespace
{
	inline constexpr float cx_EffectAlpha = 0.75f;
}

LifeStock_RecoveryEffect::LifeStock_RecoveryEffect(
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
	m_RectComponent = this->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Particle, TextureKey(U"Particles/charge.png"));
	m_RectComponent->ChangeShader(U"ChangeUV");
	m_RectComponent->ChangeBlendState(BlendState::Additive);
	auto Color = m_RectComponent->GetColor();
	Color.a = cx_EffectAlpha;
	m_RectComponent->ChangeColor(Color);
	m_RectComponent->GetGameObject()->SetCallCBufferFunc([this]() { this->SendScopedCBuffer(); });
	m_FrameSpeed = 2.f;
}

LifeStock_RecoveryEffect::~LifeStock_RecoveryEffect()
{
}


void LifeStock_RecoveryEffect::Init(void)
{
	EffectBase::Init();
}

void LifeStock_RecoveryEffect::Update(void)
{
	// 親のTransformに追従
	this->m_Transform.SetPosition(m_ParentTransform->GetPosition());
	EffectBase::Update();
}


void LifeStock_RecoveryEffect::LateUpdate(void)
{
}

void LifeStock_RecoveryEffect::Draw(void) const
{
}

void LifeStock_RecoveryEffect::Uninit(void)
{
	GameObject::Uninit();
}

void LifeStock_RecoveryEffect::SendScopedCBuffer() const
{
	const Vec2 uvSize = Vec2(1.0f / m_SplitNum.x, 1.0f / m_SplitNum.y);
	const Vec2 minUV = uvSize * m_UVpos;
	const Vec2 maxUV = minUV + uvSize;

	m_CBuffer->Update(Float4(maxUV, minUV));
	m_CBuffer->SendPS();
}
