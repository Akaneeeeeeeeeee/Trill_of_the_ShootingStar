#pragma once
#include "Bullet/ShotPattern/IShotPattern.h"

namespace {
	inline constexpr float DEFAULT_LASER_SPEED_MULTIPLIER = 1.05f; // デフォルトのレーザー弾の速度倍率
}

/*
* @brief	LaserShot クラス
* @details	レーザー状に(横一列にBulletをつなげて)弾を発射
* @author	赤根　和樹
* @date		2025-10-15
*/

class LaserShot : public IShotPattern
{
public:
	LaserShot(const ColorF& bulletcolor = Palette::Aqua, const int ammo = 5, const float speedmultiplier = DEFAULT_LASER_SPEED_MULTIPLIER);
	~LaserShot();

	void Shot(Actor* enemy) override;

private:
	int m_LaserBulletCount;
	float m_SpeedMultiplier;
};

