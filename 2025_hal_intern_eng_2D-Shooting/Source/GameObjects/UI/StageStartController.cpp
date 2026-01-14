/*+===================================================================
	File: StageStartController.cpp
	Summary: ステージ開始時のUI
	Author: 青木雄一郎
	Date: 2025/10/14
===================================================================+*/

// ===========================
//  include
// ===========================
#include "StageStartController.h"
#include "SceneController.h"
#include "App/Manager/GameManager.h"
#include "Components/Shapes/RectComponent.h"
#include "Easing.h"

// ===========================
//  定数
// ===========================
namespace
{
	inline constexpr float cx_InDuration = 0.5f;  // 入場の長さ(秒)
	inline constexpr float cx_IdleDuration = 1.5f; // 待機の長さ(秒)
	inline constexpr float cx_OutDuration = 1.5f; // 退場の長さ(秒)


	inline constexpr float cx_StartTextLayer = 400.0f;
	inline constexpr float cx_TextScale = 0.5f;

	inline constexpr Float3 TRANSITION_TO_POS = Float3(-(SCREEN_WIDTH * 2.f), 0.f, 0.f);
}

StageStartController::StageStartController(_In_ const String& In_Name)
	: UIController(In_Name, cx_InDuration, cx_OutDuration, cx_IdleDuration), m_TitleText(nullptr), m_Background(nullptr)
{
	m_StartPosIn = Float3(-WIDTH_HALF, 0.0f, 0.0f);
	m_StartPosOut = Float3(0.0f,0.0f,0.0f);
}

StageStartController::~StageStartController()
{
}

void StageStartController::Init()
{
	TextureKey tex(U"UI/Stage/start_text.png");

	auto Scene = SceneController::GetInstance().GetCurrentScene();

	auto BackGround = Scene->CreateGameObject<GameObject>(U"GameStartBG", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3);
	auto Text = Scene->CreateGameObject<GameObject>(U"GameStartText", Float3(-SCREEN_WIDTH, 0.f, 0.f), Float3::Zero(), SCREEN_SIZE3 * cx_TextScale);

	m_Background = BackGround->AddComponent<RectComponent>(U"Rect", static_cast<uint>(cx_StartTextLayer), LayerGroup_Midground, TextureKey::Empty(), ColorF(0.2f, 0.2f, 0.2f, 0.5f));

	m_TitleText = Text->AddComponent<RectComponent>(U"Rect", static_cast<uint>(cx_StartTextLayer) + 1U, LayerGroup_Midground, tex, ColorF(1.f, 1.f, 1.f, 1.0f));
	m_TitleText->ChangeLayer(static_cast<uint>(cx_StartTextLayer));

	// スピード線
	auto obj = Scene->CreateGameObject<GameObject>(U"SpeedLine", Float3((SCREEN_WIDTH * 2.f), 0.f, 0.f), Float3::Zero(), Float3(SCREEN_WIDTH * 3.f, SCREEN_HEIGHT, 0.f));
	m_Transition = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Transition, TextureKey(U"UI/speed_line.png"));
}





// ======================================================================================================================================================
// 入場時の更新 [◆]
// ======================================================================================================================================================
void StageStartController::InUpdate()
{
	float RATE = GetRate();

	m_Transition->GetGameObject()->SetPosition(Float3::Zero().lerp(TRANSITION_TO_POS, RATE));

	// 終了処理
	if (IsFinished())
	{
		m_Transition->GetGameObject()->SetPosition(TRANSITION_TO_POS);
	}
}





// ======================================================================================================================================================
// 待機児の更新 [◆]
// ======================================================================================================================================================
void StageStartController::IdleUpdate()
{
	float Rate = GetRate();
	float Ease = static_cast<float>(Ease::OutCirc(Rate));

	m_TitleText->GetGameObject()->SetPosition(m_StartPosIn.lerp(m_StartPosOut, Ease));

	// 終了処理
	if (IsFinished())
	{
	}
}

void StageStartController::OutUpdate()
{
	float Rate = GetRate();
	float Ease = static_cast<float>(Ease::InBack(Rate));

	auto TitleObj = m_TitleText->GetGameObject();
	TitleObj->SetPosition(m_StartPosOut.lerp(Float3(WIDTH_HALF + TitleObj->GetRadius(),0.0f,0.0f), Ease));
	m_Background->ChangeColor(ColorF(0.2f, 0.2f, 0.2f, std::max(0.5f - Rate * 0.5f, 0.0f)));

	// 終了処理
	if (IsFinished())
	{
		m_TitleText->SetActive(false);
		m_Background->SetActive(false);
		m_TitleText->GetGameObject()->Destroy();
		m_Background->GetGameObject()->Destroy();

		this->Destroy();
		GameManager::GetInstance().ChangeGameState(GameState::InGame);
	}
}
