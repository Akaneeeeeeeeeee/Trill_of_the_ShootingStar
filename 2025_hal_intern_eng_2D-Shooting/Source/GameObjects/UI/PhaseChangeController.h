/*+===================================================================
	File: PhaseChangeController.h
	Summary: フェーズチェンジ時のUI
	Author: 青木雄一郎
	Date: 2025/10/15
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "UIController.h"
#include "DrawRenderer.h"

// ===========================
//  前方宣言
// ===========================
class RectComponent;

class PhaseChangeController : public UIController
{
public:
	PhaseChangeController(_In_ const String& In_Name);
	~PhaseChangeController();

	void Init() override;
	void Destroy() override;

	void SendScopedCBuffer() const override;

	void SetPhaseParam(_In_ int currentPhase, _In_ int maxPhase);

private:
	void InUpdate() override;	// 入場時の更新
	void OutUpdate() override;	// 退場時の更新

private:
	std::shared_ptr<CBuffer<Float4>> m_CBuffer;
	RectComponent* m_PhaseText; // ステージ開始テキスト
	RectComponent* m_PhaseNum;
	RectComponent* m_Background;	// 背景
	RectComponent* m_SpeedLine;		// スピード線

	bool m_IsNeedTransition;
};
