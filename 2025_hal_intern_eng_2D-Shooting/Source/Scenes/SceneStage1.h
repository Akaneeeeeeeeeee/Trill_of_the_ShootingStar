/*+===================================================================
	File: SceneStage1.h
	Summary: ステージ1シーン
	Author: 青木雄一郎
	Date: 2025/10/06
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "SceneBase.h"

class SceneStage1 : public SceneBase
{
public:
	SceneStage1();
	~SceneStage1() override;
	void Init() override;
	void Uninit() override;
	void Update() override;
	void LateUpdate() override;
	void Draw() const override;

private:

	void UpdateSpawnInterval();
};
