#include "EffectBase.h"
#include "Times.h"

EffectBase::EffectBase(const String& name,
	const float lifetime,
	const Point splitnum,
	const ColorF& color,
	const Vector3D<float>& position,
	const Vector3D<float>& rotation,
	const Vector3D<float>& scale,
	std::unique_ptr<CBuffer<Float4>> cbuffer)
	: GameObject(name, position, rotation, scale)
	, m_LifeTime(lifetime)
	, m_ElapsedTime(0.0f)
	, m_FrameSpeed(1.f)
	, m_Color(color)
	, m_SplitNum(splitnum)
	, m_UVpos(Vector2::Zero())
	, m_CBuffer(std::move(cbuffer))
	, m_RoopNum(1)
	, m_RoopNumCounter(0)
{
}



void EffectBase::Init(void)
{
}


void EffectBase::Update()
{
	/*m_ElapsedTime += static_cast<float>(Times::DeltaTime()) * m_FrameSpeed;

	const int totalFrames = m_SplitNum.x * m_SplitNum.y;
	const float t = std::fmod(m_ElapsedTime / m_LifeTime, 1.0f);
	const int currentFrame = static_cast<int>(t * totalFrames);

	m_UVpos.x = static_cast<float>(currentFrame % m_SplitNum.x);
	m_UVpos.y = static_cast<float>(currentFrame / m_SplitNum.x);*/

	m_ElapsedTime += static_cast<float>(Times::DeltaTime());
	//m_ElapsedTime += static_cast<float>(Times::DeltaTime()) * m_FrameSpeed;

	// 経過時間を 0～1 に正規化
	float t = Math::Clamp(m_ElapsedTime / (m_LifeTime / m_RoopNum), 0.0f, 1.0f);

	// 線形補間で「どのフレームを表示するか」を決定
	int totalFrames = m_SplitNum.x * m_SplitNum.y;
	float frameIndexFloat = t * totalFrames;   // 小数で計算
	int frameIndex = static_cast<int>(frameIndexFloat); // 整数に丸める
	frameIndex = static_cast<int>(Math::Clamp(static_cast<float>(frameIndex), 0.0f, static_cast<float>(totalFrames - 1)));

	// UV座標を計算（1フレームの大きさは固定）
	m_UVpos.x = static_cast<float>(frameIndex % m_SplitNum.x);
	m_UVpos.y = static_cast<float>(frameIndex / m_SplitNum.x);

	if (frameIndex >= totalFrames - 1)
	{
		++m_RoopNumCounter;
		m_ElapsedTime = 0.0f;
	}

	if (m_RoopNumCounter >= m_RoopNum)
	{
		Destroy();
	}
}
