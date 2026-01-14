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

#include "GameOverController.h"
#include "RectComponent.h"

#include "SceneController.h"
#include "SceneTitle.h"
#include "Easing.h"
#include "DebugTool/Console.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！ [◆]
// ======================================================================================================================================================
GameOverController::GameOverController(const String& name)
	: UIController(name, IN_DURATION, OUT_DURATION, IDLE_DURATION)
	, m_BG(nullptr)
	, m_Title(nullptr)
	, m_Fade(nullptr)
{
}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void GameOverController::Init()
{
	const auto& SCENE = SceneController::GetInstance().GetCurrentScene();
	TextureKey tex(U"UI/Result/game_over.png");

	// 背景
	auto obj = SCENE->CreateGameObject<GameObject>(U"GameOverBG", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3);
	m_BG = obj->AddComponent<RectComponent>(U"Rect", LAYER, LayerGroup_UI, TextureKey::Empty(), ColorF::Zero());

	// タイトル
	obj = SCENE->CreateGameObject<GameObject>(U"GameOverTitle", Float3(0.f, TITLE_BEGIN_POS_Y, 0.f), Float3::Zero(), SCREEN_SIZE3 * 0.75f);
	m_Title = obj->AddComponent<RectComponent>(U"Rect", LAYER + 1U, LayerGroup_UI, tex, Palette::White);

	// フェード用スプライト
	obj = SCENE->CreateGameObject<GameObject>(U"GameOverFade", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3);
	m_Fade = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Transition, TextureKey::Empty(), ColorF::Zero());
}





// ======================================================================================================================================================
// 入場時の更新 [◆]
// ======================================================================================================================================================
void GameOverController::InUpdate()
{
	const float RATE = GetRate();
	const float EASE_CIRC = static_cast<float>(Ease::OutCirc(RATE));
	const float EASE_BOUNCE = static_cast<float>(Ease::OutBack(RATE));
	const Float3 TITLE_FROM(0.f, TITLE_BEGIN_POS_Y, 0.f);
	const Float3 TITLE_TO(0.f, TITLE_END_POS_Y, 0.f);

	// 更新
	m_BG->ChangeColor(ColorF(0.f, 0.f, 0.f, EASE_CIRC * BG_ALPHA_MAX));
	m_Title->GetGameObject()->SetPosition(TITLE_FROM.lerp(TITLE_TO, EASE_BOUNCE));

	// 終了処理
	if (IsFinished())
	{
		m_BG->ChangeColor(ColorF(0.f, 0.f, 0.f, BG_ALPHA_MAX));
		m_Title->GetGameObject()->SetPosition(TITLE_TO);
	}
}





// ======================================================================================================================================================
// 待機時の更新 [◆]
// ======================================================================================================================================================
void GameOverController::IdleUpdate()
{
	const float TIME = CurrentTime();
	const float RATE = GetRate();
	const float BEGIN_ANIM_RATE = TIME / CHANGE_MOVE_BEGIN;
	const float END_ANIM_RATE = TIME / CHANGE_MOVE_END;

	// 一度だけアニメーションをはさむ
	if (1.f <= BEGIN_ANIM_RATE && END_ANIM_RATE < 1.f)
	{
		const float ANIM_RATE = TIME / CHANGE_MOVE_END;
		const float EASE_CIRC = static_cast<float>(Ease::InOutCirc(ANIM_RATE));
		const Float3 ROT_TO(0.f, 0.f, TITLE_END_ROT);

		m_Title->GetGameObject()->SetRotation(Float3::Zero().lerp(ROT_TO, EASE_CIRC));
	}

	// 恒常アニメーション
	{
		// 波は徐々に大きくする
		const float WAVE = (std::cosf(TIME * MOVE_INTERVAL) * MOVE_AMOUNT) * RATE;
		const Float3 TITLE_POS(0.f, TITLE_END_POS_Y + WAVE, 0.f);

		m_Title->GetGameObject()->SetPosition(TITLE_POS);
	}
}





// ======================================================================================================================================================
// 退場時の更新 [◆]
// ======================================================================================================================================================
void GameOverController::OutUpdate()
{
	const float RATE = GetRate();
	const float EASE_BACK = static_cast<float>(Ease::InBack(RATE * 2.f));
	const float EASE_CUBIC = static_cast<float>(Ease::InOutQuint(RATE));
	const float WAVE = std::cosf(GetDuration(State::Idle) * MOVE_INTERVAL) * MOVE_AMOUNT;
	const Float3 TITLE_FROM(0.f, TITLE_END_POS_Y + WAVE, 0.f);	// 前回のステートの座標を開始位置にする
	const Float3 TITLE_TO(0.f, TITLE_OUT_POS_Y, 0.f);

	m_Title->GetGameObject()->SetPosition(TITLE_FROM.lerp(TITLE_TO, EASE_BACK));
	m_Fade->ChangeColor(ColorF(0.f, 0.f, 0.f, EASE_CUBIC));

	// 終了処理
	if (IsFinished())
	{
		m_Fade->ChangeColor(Palette::Black);
		m_Title->GetGameObject()->SetPosition(TITLE_TO);
		SceneController::GetInstance().ChangeScene<SceneTitle>();
	}
}
