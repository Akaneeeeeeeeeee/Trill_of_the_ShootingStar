/*+===================================================================
	File: SceneTitle.h
	Summary: タイトルシーン
	Author: 青木雄一郎 & 庄司	一路
	Date: 2025/10/03
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "SceneBase.h"

class SceneTitle : public SceneBase
{
public:
	SceneTitle();
	~SceneTitle() override;

	void Init() override;
	void Uninit() override;
	void Update() override;
	void LateUpdate() override;
	void Draw() const override;

private:

	void FadeIn();
	void FadeOut();

	void StartMethod();

	void ContinueMethod();

	void ExitMethod();
};
