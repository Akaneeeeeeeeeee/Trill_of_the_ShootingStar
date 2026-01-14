/*+===================================================================
	File: StageStartController.h
	Summary: ステージ開始時のUI
	Author: 青木雄一郎
	Date: 2025/10/14
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "UIController.h"

// ===========================
//  前方宣言
// ===========================
class RectComponent;

class StageStartController : public UIController
{
public:
	StageStartController(_In_ const String& In_Name);
	~StageStartController();

	void Init() override;

private:
	void InUpdate() override;	// 入場時の更新
	void IdleUpdate() override;	// 待機時の更新
	void OutUpdate() override;	// 退場時の更新

private:
	RectComponent* m_TitleText; // ステージ開始テキスト
	RectComponent* m_Background; // 背景
	RectComponent* m_Transition; // トランジション
	std::shared_ptr<Texture> m_TitleTexture;
	Float3 m_StartPosIn;
	Float3 m_StartPosOut;
};
