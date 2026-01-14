// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 攻撃モードの表示オブジェクト ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/22
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "GameObject.h"
#include "Textures.h"
#include "Actor.h"
#include "DrawRenderer.h"
#include "ButtonTutorial.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// 攻撃モード表示オブジェクト [◆]
// ======================================================================================================================================================
class AttackModeUI : public GameObject
{
	// 定数
	static constexpr Float3 UI_SCALE = Float3(360.f, 360.f, 1.f);									// UIの大きさ
	static constexpr Float3 UI_POS = Float3(WIDTH_HALF, HEIGHT_HALF - ButtonTutorial::HEIGHT, 0.f);	// UIの表示位置
	static constexpr float CHANGE_DURATION = 0.15f;													// モード変更の所要時間
	static constexpr float CHANGE_DEGREE_AMOUNT = Math::ToRadians(72.f);							// モード変更により変更する角度

	class Player* m_Player;						// プレイヤー
	class RectComponent* m_Rect;				// UI
	TextureKey m_Mask;							// マスク
	std::unique_ptr<CBuffer<Float4>> m_CBuffer;	// 定数バッファ

	Actor::ShotMode m_OldMode;	// 前回のモード
	float m_CurrentTime;		// 現在の時間
	float m_StartDegree;		// アニメーション開始時の角度
	float m_TargetDegree;		// 目標角度

	bool m_IsPlaying;			// アニメーションが再生しているか

public:

	AttackModeUI(Player* player);

	void Init() override;
	void Update() override;
	void SendScopedCBuffer() const override;

private:

	void CheckUpdate();
	void AnimationUpdate();
};
