// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ポーズ制御くん ]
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

#include "PauseController.h"
#include "RectComponent.h"
#include "Button.h"

#include "SceneController.h"
#include "GameManager.h"
#include "SceneTitle.h"
#include "EventSystem.h"

#include "KeyConfig.h"
#include "Times.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！ [◆]
// ======================================================================================================================================================
PauseController::PauseController(const String& name)
	: UIController(name, IN_DURATION, OUT_DURATION)
	, m_BG(nullptr)
	, m_TitleText(nullptr)
	, m_Continue(nullptr)
	, m_ToTitle(nullptr)
{
}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void PauseController::Init()
{
	const auto& SCENE = SceneController::GetInstance().GetCurrentScene();
	TextureKey tex(U"UI/Pause/title.png");

	// 背景
	auto obj = SCENE->CreateGameObject<GameObject>(U"PauseBG", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3);
	m_BG = obj->AddComponent<RectComponent>(U"Rect", LAYER, LayerGroup_UI, TextureKey::Empty(), ColorF::Zero());

	// タイトル
	obj = SCENE->CreateGameObject<GameObject>(U"PauseTitle", Float3(0.f, -300.f, 0.f), Float3::Zero(), SCREEN_SIZE3 * 0.25f);
	m_TitleText = obj->AddComponent<RectComponent>(U"Rect", LAYER, LayerGroup_UI, tex, COLOR_EMPTY);

	// ゲームを続ける
	std::function<void()> pClose = std::bind(&PauseController::PauseClose, this);
	obj = SCENE->CreateGameObject<GameObject>(U"PauseContinue", Float3(0.f, -50.f, 0.f), Float3::Zero(), Button::DEFAULT_SIZE);
	m_Continue = obj->AddComponent<Button>(U"Button", U"ゲームを続ける", pClose);
	m_Continue->ChangeLayer(LAYER);
	m_Continue->SetActive(false);

	// タイトルへ戻る
	std::function<void()> ChangeTitle = std::bind(&PauseController::ToTitleButtonEvent, this);
	obj = SCENE->CreateGameObject<GameObject>(U"PauseToTitle", Float3(0.f, 50.f, 0.f), Float3::Zero(), Button::DEFAULT_SIZE);
	m_ToTitle = obj->AddComponent<Button>(U"Button", U"タイトルへ戻る", ChangeTitle);
	m_ToTitle->ChangeLayer(LAYER);
	m_ToTitle->SetActive(false);

	m_Continue->SetBeside(m_ToTitle, Button::Side::Down);
	m_Continue->SetBeside(m_ToTitle, Button::Side::Up);
	m_ToTitle->SetBeside(m_Continue, Button::Side::Up);
	m_ToTitle->SetBeside(m_Continue, Button::Side::Down);
}





// ======================================================================================================================================================
// ポーズをトグル [◆]
// ======================================================================================================================================================
void PauseController::PauseToggle()
{
	if (IsPlaying()) return;

	if(m_State == State::Idle)
		GameManager::GetInstance().ChangeGameState(GameState::InGame);
	else
		GameManager::GetInstance().ChangeGameState(GameState::Pause);
	// 待機中なら退場、Noneなら入場
	m_State == State::Idle ? PlayOut() : PlayIn();

}





// ======================================================================================================================================================
// ポーズを開く [◆]
// ======================================================================================================================================================
void PauseController::PauseOpen()
{
	if (!IsPlaying())
		PlayIn();

	GameManager::GetInstance().ChangeGameState(GameState::Pause);
}





// ======================================================================================================================================================
// ポーズを閉じる [◆]
// ======================================================================================================================================================
void PauseController::PauseClose()
{
	if (!IsPlaying())
		PlayOut();

	GameManager::GetInstance().ChangeGameState(GameState::InGame);
}





// ======================================================================================================================================================
// 共通する更新処理 [◆]
// ======================================================================================================================================================
void PauseController::CommonUpdate()
{
	// ポーズのトグル
	if (KeyConfig::IsPause())
		PauseToggle();

	// TODO: 画面動かせ！
}





// ======================================================================================================================================================
// 入場の更新 [◆]
// ======================================================================================================================================================
void PauseController::InUpdate()
{
	const float RATE = GetRate();

	// 更新
	m_BG->ChangeColor(ColorF(0.f, 0.f, 0.f, RATE * BG_ALPHA_MAX));
	m_TitleText->ChangeColor(ColorF(1.f, 1.f, 1.f, RATE));
	Times::timeScale = 1.f - RATE;

	// 終了処理
	if (IsFinished())
	{
		// ラストはクランプ！
		m_BG->ChangeColor(ColorF(0.f, 0.f, 0.f, BG_ALPHA_MAX));
		m_TitleText->ChangeColor(ColorF(1.f, 1.f, 1.f, 1.f));
		Times::timeScale = 0.f;
		m_Continue->SetActive(true);
		m_ToTitle->SetActive(true);
		EventSystem::Main()->ChangeTargetButton(m_Continue);
	}
}





// ======================================================================================================================================================
// 退場の更新 [◆]
// ======================================================================================================================================================
void PauseController::OutUpdate()
{
	const float RATE = 1.f - GetRate();

	// 更新
	m_BG->ChangeColor(ColorF(0.f, 0.f, 0.f, RATE * BG_ALPHA_MAX));
	m_TitleText->ChangeColor(ColorF(1.f, 1.f, 1.f, RATE));
	Times::timeScale = RATE;

	m_Continue->SetActive(false);
	m_ToTitle->SetActive(false);
	EventSystem::Main()->ChangeTargetButton(nullptr);

	// 終了処理
	if (IsFinished())
	{
		// ラストはクランプ！
		m_BG->ChangeColor(COLOR_EMPTY);
		m_TitleText->ChangeColor(ColorF(1.f, 1.f, 1.f, 0.f));
		Times::timeScale = 1.f;
	}
}

void PauseController::ToTitleButtonEvent()
{
	Times::timeScale = 1.f;
	auto& Game = GameManager::GetInstance();
	Game.ChangeToTitle();
	Game.Reset();
}
