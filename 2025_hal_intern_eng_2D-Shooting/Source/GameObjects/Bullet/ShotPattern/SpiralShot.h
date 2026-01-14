#pragma once
#include "IShotPattern.h"

/*
* @brief	SpiralShot クラス
* @details	螺旋状に弾を発射する
* @author	赤根　和樹
* @date		2025-10-15
*/
class SpiralShot : public IShotPattern
{
public:
	SpiralShot(const ColorF& bulletcolor = Palette::Mediumpurple, const int ammo = DEFAULT_SPIRALSHOT_COUNT, const float spiralangle = DEFAULT_SPIRAL_ANGLE);
	~SpiralShot();

	void Shot(Actor* actor) override; // 純粋仮想関数

private:
	float m_SpiralAngle;		// 発射位置の回転角度
	float m_SpiralRadius;		// 発射位置の半径（螺旋の広がり）
	float m_RadiusIncrement;	// 半径が広がる速度
	float m_AngleIncrement;		// 角度が回転する速度
};
