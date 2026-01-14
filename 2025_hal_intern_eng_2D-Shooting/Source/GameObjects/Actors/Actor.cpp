#include "Actor.h"
#include "Bullet/ShotPattern/SingleShot.h"
#include "Bullet/ShotPattern/CircleShot.h"
#include "Bullet/ShotPattern/WideShot.h"
#include "Bullet/ShotPattern/SpiralShot.h"
#include "Bullet/ShotPattern/LaserShot.h"

Actor::Actor(const String& name,
	const std::initializer_list<ShotMode>& modes,
	const Vector3D<float>& position, const Vector3D<float>& rotation, const Vector3D<float>& scale,
	const Vector3D<float>& direction,
	const Parameters& params,
	const Vector3& spawnposition,
	const ColorF& bulletcolor)
	: GameObject(name, position, rotation, scale),
	m_Direction(direction),
	m_Parameters(params),
	m_IsShooting(false),
	m_ShotDirection(Vector3::Zero()),
	m_SpawnPosition(spawnposition),
	m_BulletColor(bulletcolor)
{
	// 攻撃方法登録
	RegisterShotPattern(modes, bulletcolor);
}


Actor::~Actor()
{
}


void Actor::RegisterShotPattern(const std::initializer_list<ShotMode>& modes, const ColorF& bulletcolor)
{
	for (const auto& mode : modes)
	{
		const int modeIndex = static_cast<int>(mode);
		// すでに登録されている場合レベルを上げる
		if (m_ShotPatterns[modeIndex])
		{
			m_ShotPatterns[modeIndex]->IncreaseShotLevel();
			continue;
		}

		switch (mode)
		{
		case ShotMode::Single:
			m_ShotPatterns[modeIndex] = std::make_unique<SingleShot>(bulletcolor);
			break;
		case ShotMode::Wide:
			m_ShotPatterns[modeIndex] = std::make_unique<WideShot>(bulletcolor);
			break;
		case ShotMode::Circle:
			m_ShotPatterns[modeIndex] = std::make_unique<CircleShot>(bulletcolor);
			break;
		case ShotMode::Spiral:
			m_ShotPatterns[modeIndex] = std::make_unique<SpiralShot>(bulletcolor);
			break;
		case ShotMode::Laser:
			m_ShotPatterns[modeIndex] = std::make_unique<LaserShot>(bulletcolor);
			break;
			/*case ShotMode::Missile:
			m_ShotPatterns.push_back(std::make_unique<MissileShot>());
			break;*/
		default:
			break;
		}
	}
}

int Actor::GetCurrentShotLevel(void) const
{
	const int modeIndex = m_Parameters.m_ShotModeIndex;
	if (m_ShotPatterns[modeIndex])
	{
		return m_ShotPatterns[modeIndex]->GetShotLevel();
	}
	return 0;
}

void Actor::SetCurrentShotLevel(const int level)
{
	const int modeIndex = m_Parameters.m_ShotModeIndex;
	if (m_ShotPatterns[modeIndex])
	{
		m_ShotPatterns[modeIndex]->SetShotLevel(level);
	}
}

void Actor::ResetShotMode() noexcept
{
	for (auto& itr : m_ShotPatterns)
		itr.reset();
}

void Actor::SetShotLevel(_In_ const ShotMode In_Mode, _In_ const int In_Level) noexcept
{
	int Index = static_cast<int>(In_Mode);
	if (In_Mode == ShotMode::None || Index >= static_cast<int>(ShotMode::MODE_MAX))
		return;

	m_ShotPatterns[Index]->SetShotLevel(In_Level);
}

std::vector<std::pair<Actor::ShotMode,int>> Actor::GetAllShotPatternData() const noexcept
{
	std::vector<std::pair<ShotMode, int>> Result;

	for (int i = 0; i < static_cast<int>(ShotMode::MODE_MAX); ++i)
	{
		if (m_ShotPatterns[i])
			Result.push_back(std::make_pair(static_cast<ShotMode>(i),m_ShotPatterns[i]->GetShotLevel()));
	}

	return Result;
}
