/*+===================================================================
	File: BossHpBar.h
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/21
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "HealthBarController.h"

class BossHpBar : public GameObject
{
public:
	BossHpBar(const String& name,
		const Float3& position,
		const Float3& scale,
		const Float3& BarPossOffset,
		const float BarScaleRate);
	~BossHpBar();

	void Update() override;

	void Uninit() override;

	void SetFillRate(_In_ float In_Rate) noexcept;

	void Destroy() override;

private:
	GameObject* m_Frame;
	HealthBarController* m_HealthBar;
};
