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

#include "GameClearController.h"
#include "EventSystem.h"
#include "GameDataManager.h"
#include "GameManager.h"
#include "RectComponent.h"
#include "Button.h"

#include "SceneController.h"
#include "SceneTitle.h"
#include "Easing.h"
#include "Player.h"
#include "KeyConfig.h"
#include "DebugTool/Console.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！ [◆]
// ======================================================================================================================================================
GameClearController::GameClearController(const String& name)
	: UIController(name, IN_DURATION, OUT_DURATION, -1.f)
	, m_ToNextStage(nullptr)
	, m_ToTitle(nullptr)
	, m_NowSelect(0)
	, m_IsSelectTitle(false)
	, m_IsPressWholeTime(false)
	, m_IsConfirmed(false)
	, m_BG(nullptr)
	, m_Title(nullptr)
	, m_SpeedLine(nullptr)
{

}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void GameClearController::Init()
{
	const auto& SCENE = SceneController::GetInstance().GetCurrentScene();
	TextureKey titleTex(String(TEX_PATH) + U"game_clear.png");
	TextureKey spdLineTex(String(TEX_PATH) + U"../speed_line.png");

	// 背景
	auto obj = SCENE->CreateGameObject<GameObject>(U"GameClearBG", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3);
	m_BG = obj->AddComponent<RectComponent>(U"Rect", LAYER, LayerGroup_UI, TextureKey::Empty(), BG_COLOR);

	// タイトル
	obj = SCENE->CreateGameObject<GameObject>(U"GameClearTitle", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3 * TITLE_SCALE);
	m_Title = obj->AddComponent<RectComponent>(U"Rect", LAYER + 1U, LayerGroup_UI, titleTex, ColorF(1.f, 1.f, 1.f, 0.f));

	// スピード線
	obj = SCENE->CreateGameObject<GameObject>(U"Claer_SpeedLine", Float3((SCREEN_WIDTH * 2.f), 0.f, 0.f), Float3::Zero(), Float3(SCREEN_WIDTH * 3.f, SCREEN_HEIGHT, 0.f));
	m_SpeedLine = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Transition, spdLineTex, Palette::White);

	// 次のシーンへ
	auto& DataManager = GameDataManager::GetInstance();
	int MaxStageNum = DataManager.GetMaxStageNum();
	int CurrentStage = DataManager.GetCurrentStage();

	std::function<void()> TotNext = std::bind(&GameClearController::SelectNext, this);
	std::function<void()> ToTitle = std::bind(&GameClearController::SelectTitle, this);

	auto TitleButton = SCENE->CreateGameObject<GameObject>(U"GameClearToTitle", Float3(0.f, 150.f, 0.f), Float3::Zero(), Button::DEFAULT_SIZE);
	m_ToTitle = TitleButton->AddComponent<Button>(U"Button", U"タイトルへ戻る", ToTitle);
	m_ToTitle->ChangeLayer(LAYER);
	m_ToTitle->SetActive(false);

	// 次のステージへ行くボタンは、最大ステージ数に達していなければ生成
	if (CurrentStage + 1 < MaxStageNum)
	{
		obj = SCENE->CreateGameObject<GameObject>(U"GameClearToNext", Float3(0.f, 250.f, 0.f), Float3::Zero(), Button::DEFAULT_SIZE);
		m_ToNextStage = obj->AddComponent<Button>(U"Button", U"次のステージへ", TotNext);
		m_ToNextStage->ChangeLayer(LAYER);
		m_ToNextStage->SetActive(false);
		// ボタン同士を接続
		m_ToNextStage->SetBeside(m_ToTitle, Button::Side::Up);
		m_ToNextStage->SetBeside(m_ToTitle, Button::Side::Down);
		m_ToTitle->SetBeside(m_ToNextStage, Button::Side::Up);
		m_ToTitle->SetBeside(m_ToNextStage, Button::Side::Down);
	}
}





// ======================================================================================================================================================
// 後更新処理 [◆]
// ======================================================================================================================================================
void GameClearController::LateUpdate()
{
	if (!m_IsPressWholeTime) return;

	// 離したらフラグをおろす
	m_IsPressWholeTime = !KeyConfig::IsConfirm();
}





// ======================================================================================================================================================
// 入場時の更新 [◆]
// ======================================================================================================================================================
void GameClearController::InUpdate()
{
	// データセーブ開始
	// すでに非同期でセーブが始まっている場合は無視される
	GameManager::GetInstance().CallAsyncDataSave();

	const float RATE = GetRate();
	const float EASE_BACK = static_cast<float>(Ease::OutBack(RATE));

	if (RATE <= 0.001f) SceneController::GetInstance().PlayFlash(0.5f);
	m_BG->ChangeColor(ColorF(BG_COLOR.r, BG_COLOR.g, BG_COLOR.b, std::min(BG_ALPHA_MAX, RATE * 2.f)));
	m_Title->GetGameObject()->SetScale(SCREEN_SIZE3.lerp((SCREEN_SIZE3 * TITLE_SCALE), EASE_BACK));
	m_Title->ChangeColor(ColorF(1.f, 1.f, 1.f, std::min(1.f, (EASE_BACK * 1.5f))));

	// 終了処理
	if (IsFinished())
	{
		m_BG->ChangeColor(ColorF(BG_COLOR.r, BG_COLOR.g, BG_COLOR.b, BG_ALPHA_MAX));
		m_Title->GetGameObject()->SetScale(SCREEN_SIZE3 * TITLE_SCALE);
		m_Title->ChangeColor(Palette::White);
		m_ToTitle->SetActive(true);
		if(m_ToNextStage)
			m_ToNextStage->SetActive(true);

		switch (m_NowSelect)
		{
		case 0: EventSystem::Main()->ChangeTargetButton(m_ToTitle); break;
		case 1: EventSystem::Main()->ChangeTargetButton(m_ToNextStage); break;
		default: m_NowSelect = 0; break;
		}

		KeyConfig::canMove = false;
		m_IsPressWholeTime = KeyConfig::IsPressConfirm();	// ここで押しっぱなしかどうか判定する
	}
}





// ======================================================================================================================================================
// 退場時の更新 [◆]
// ======================================================================================================================================================
void GameClearController::OutUpdate()
{
	const float RATE = GetRate();
	const Float3 POS_FROM = Float3((SCREEN_WIDTH * 2.f), 0.f, 0.f);

	m_SpeedLine->GetGameObject()->SetPosition(POS_FROM.lerp(Float3::Zero(), RATE));

	if (IsFinished())
	{
		m_SpeedLine->GetGameObject()->SetPosition(Float3::Zero());
		auto& Game = GameManager::GetInstance();
		if (m_IsSelectTitle)
			Game.ChangeToTitle();
		else
			Game.ChangeNextStage();

		Game.WaitDataSaveComplete(); // データセーブ完了待機

		KeyConfig::canMove = true;
	}
}

void GameClearController::SelectTitle()
{
	if (m_IsPressWholeTime) return;		// 一度離してからじゃないと通さない！
	if (m_IsConfirmed) return;			// 選択肢を一度でも選択していたら返す

	m_IsSelectTitle = true;
	m_IsConfirmed = true;
	PlayOut();
}

void GameClearController::SelectNext()
{
	
	if (m_IsPressWholeTime) return;		// 一度離してからじゃないと通さない！
	if (m_IsConfirmed) return;			// 選択肢を一度でも選択していたら返す

	m_IsSelectTitle = false;
	m_IsConfirmed = true;
	PlayOut();
}
