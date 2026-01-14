#pragma once
#include "IShotPattern.h"


/*
* @brief	SingleShot クラス
* @details	単発射撃パターン
* @author	赤根　和樹
* @date		2025-10-15
*/
class SingleShot : public IShotPattern
{
public:
	SingleShot(const ColorF& bulletcolor = Palette::Cyan, const int ammo = 1);
	~SingleShot();

	void Shot(Actor* actor) override;

private:

};


