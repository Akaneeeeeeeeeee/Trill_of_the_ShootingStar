#pragma once
#include "IShotPattern.h"

// ===============================
//  前方宣言
// ===============================
class BulletPoolObj;

/*
* @brief	WideShot クラス
* @details	扇形ショットの射撃パターン
* @author	赤根　和樹
* @date		2025-10-15
*/
class WideShot : public IShotPattern
{
public:
	WideShot(const ColorF& bulletcolor = Palette::Yellow, const int count = DEFAULT_WIDESHOT_COUNT, const float angle = DEFAULT_WIDE_ANGLE);
	~WideShot();

	void Shot(Actor* actor) override;

private:
	float m_WideAngle;		// ワイドショットの角度
};

