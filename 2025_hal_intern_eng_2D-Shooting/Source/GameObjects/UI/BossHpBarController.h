/*+===================================================================
	File: BossHpBarController.h
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/21
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "BossHpBar.h"

// ===========================
//  前方宣言
// ===========================
class SceneBase;

class BossHpBarController
{
public:
	BossHpBarController();
	~BossHpBarController();

	void SetScene(SceneBase* pScene) { m_pScene = pScene; }

	BossHpBar* CreateBossHpBar();

private:
	int m_BarCount;
	SceneBase* m_pScene;
	std::list<BossHpBar*> m_BossHpBarList;
};
