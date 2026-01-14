// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ゲームオーバー管理ゲームオブジェクト ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/09
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "UIController.h"
#include <Siv3D.hpp>

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// リザルト管理くん [◆]
// ======================================================================================================================================================
class GameOverController : public UIController
{
	static constexpr uint LAYER = 300U;					// ゲームオーバーのレイヤー
	static constexpr float BG_ALPHA_MAX = 0.75f;		// 背景の最大不透明度
	static constexpr float IN_DURATION = 0.5f;			// 入場の所要時間
	static constexpr float IDLE_DURATION = 3.f;			// 待機の所要時間
	static constexpr float OUT_DURATION = 3.f;			// 退場の所要時間
	static constexpr float TITLE_BEGIN_POS_Y = -500.f;	// ゲームオーバー入場開始時のタイトル位置
	static constexpr float TITLE_END_POS_Y = 0.f;		// ゲームオーバー入場終了時のタイトル位置
	static constexpr float TITLE_OUT_POS_Y = 1080.f;	// ゲームオーバー退場終了時のタイトル位置
	static constexpr float TITLE_END_ROT = 0.15f;		// ゲームオーバー入場終了時の傾き
	static constexpr float MOVE_AMOUNT = 50.f;			// 移動量の倍率
	static constexpr float MOVE_INTERVAL = 1.5f;		// 移動間隔の倍率
	static constexpr float CHANGE_MOVE_BEGIN = 0.2f;	// 一定期間のアニメーションの開始タイミング
	static constexpr float CHANGE_MOVE_END = 0.5f;		// 一定期間のアニメーションの終了タイミング

	class RectComponent* m_BG;		// 背景
	RectComponent* m_Title;			// 見出し
	RectComponent* m_Fade;			// フェード用スプライト

public:

	GameOverController(const String& name = U"Game Over");

	void Init() override;

private:

	void InUpdate() override;	// 入場時の更新
	void IdleUpdate() override;	// 待機時の更新
	void OutUpdate() override;	// 退場時の更新
};
