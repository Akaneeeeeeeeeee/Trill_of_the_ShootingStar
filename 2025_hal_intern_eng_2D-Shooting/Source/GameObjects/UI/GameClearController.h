// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ゲームクリア管理ゲームオブジェクト ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/10
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "UIController.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// 構造体 [◆]
// ======================================================================================================================================================
class GameClearController : public UIController
{
	// 定数
	static constexpr const char32_t* TEX_PATH = U"UI/Result/";
	static constexpr uint LAYER = 400U;									// ゲームクリアのレイヤー
	static constexpr float IN_DURATION = 1.5f;							// 入場の所要時間
	static constexpr float OUT_DURATION = 0.5f;							// 退場の所要時間
	static constexpr float TITLE_SCALE = 0.75f;							// タイトルの拡大率
	static constexpr float BG_ALPHA_MAX = 0.5f;							// 背景の最大不透明度
	static constexpr ColorF BG_COLOR = ColorF(1.f, 0.75f, 0.f, 0.f);	// 背景色

	class RectComponent* m_BG;		// 背景
	RectComponent* m_Title;			// 見出し
	RectComponent* m_SpeedLine;		// トランジション用スピード線
	class Button* m_ToNextStage;	// プレイヤーの準備を待つ用のボタン
	class Button* m_ToTitle;		// タイトルへ戻る用のボタン

	ParticleSystem2D confetti;

	int m_NowSelect;		// 現在選択されているUI
	bool m_IsSelectTitle;	// タイトルへ移動するかどうか
	bool m_IsPressWholeTime;// ずっと決定（攻撃）を押しっぱなしかどうか
	bool m_IsConfirmed;		// シーン遷移へ行ったかどうか

public:

	GameClearController(const String& name = U"Game Clear");

	void Init() override;
	void LateUpdate() override;

private:

	void InUpdate() override;	// 入場時の更新
	void OutUpdate() override;	// 退場時の更新

	void SelectTitle();	// タイトルへ移動
	void SelectNext();	// 次のUIへ移動
};
