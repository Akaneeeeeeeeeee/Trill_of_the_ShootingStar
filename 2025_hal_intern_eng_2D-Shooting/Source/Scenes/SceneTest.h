#pragma once
#include "SceneBase.h"

/*
* @brief	テストシーン
* @details	テストシーンのクラス
* @author	赤根　和樹
* @date		2025-10-06
*/
class SceneTest : public SceneBase
{
public:
	SceneTest();
	~SceneTest() override;

	void Init() override;
	void Uninit() override;
	void Update() override;
	void LateUpdate() override;
	void Draw() const override;
};
