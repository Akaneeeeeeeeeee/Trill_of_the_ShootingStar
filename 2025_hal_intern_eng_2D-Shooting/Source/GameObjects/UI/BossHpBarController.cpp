/*+===================================================================
	File: BossHpBarController.cpp
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/21
===================================================================+*/

// ===========================
//  include
// ===========================
#include "BossHpBarController.h"
#include "SceneBase.h"
#include "RectComponent.h"

// ===========================
//  定数定義
// ===========================
namespace
{
	inline constexpr Float3 cx_BarScale = Float3(600.0f, 100.0f, 0.0f);
	inline constexpr Float3 cx_BarOriginPos = Float3(WIDTH_HALF - (cx_BarScale.x * 0.5f), -HEIGHT_HALF + (cx_BarScale.y * 0.5f), 0.0f);
	inline constexpr Float3 cx_BarOffset = Float3(0.0f, -110.0f, 0.0f);

	inline constexpr Float3 cx_OffsetRelativeToFrame = Float3(-21.5f, 0.0f, 0.0f);
	inline constexpr float cx_ScaleRateRelativeToFrame = 0.845f;
}

BossHpBarController::BossHpBarController()
	: m_BarCount(0)
{
}

BossHpBarController::~BossHpBarController()
{
}

BossHpBar* BossHpBarController::CreateBossHpBar()
{
	Float3 BarPos = cx_BarOriginPos + (cx_BarOffset * static_cast<float>(m_BarCount));

	auto HpBar = m_pScene->CreateGameObject<BossHpBar>(
		U"Boss Hp Bar " + Format(m_BarCount),
		BarPos,
		cx_BarScale,
		cx_OffsetRelativeToFrame,
		cx_ScaleRateRelativeToFrame
	);

	++m_BarCount;

	m_BossHpBarList.push_back(HpBar);

	return HpBar;
}
