/*+===================================================================
	File: SceneStage2.h
	Summary: ステージ2シーン
	Author: 青木雄一郎
	Date: 2025/10/03
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "SceneBase.h"

class SceneStage2 : public SceneBase
{
public:
	SceneStage2();
	~SceneStage2() override;
	void Init() override;
	void Uninit() override;
	void Update() override;
	void LateUpdate() override;
	void Draw() const override;

private:

	void UpdateSpawnInterval();
};
