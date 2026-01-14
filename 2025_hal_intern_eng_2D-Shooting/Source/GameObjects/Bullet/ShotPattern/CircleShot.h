#pragma once
#include "IShotPattern.h"


/*
* @brief	CircleShot クラス
* @details	円形に弾を発射
* @author	赤根　和樹
* @date		2025-10-15
*/
class CircleShot : public IShotPattern
{
public:
	CircleShot(const ColorF& bulletcolor = Palette::Aqua, const int ammo = DEFAULT_CIRCLESHOT_COUNT);
	~CircleShot();

	void Shot(Actor* actor) override;

private:
	
};
