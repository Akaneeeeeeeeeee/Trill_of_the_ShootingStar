/*+===================================================================
	File: PhaseChangeController.cpp
	Summary: フェーズチェンジ時のUI
	Author: 青木雄一郎
	Date: 2025/10/15
===================================================================+*/

// ===========================
//  include
// ===========================
#include "PhaseChangeController.h"
#include "SceneController.h"
#include "App/Manager/GameManager.h"
#include "Components/Shapes/RectComponent.h"
#include "Easing.h"

// ===========================
//  定数
// ===========================
namespace
{
	inline constexpr float cx_InDuration = 1.5f;	// 入場の長さ(秒)
	inline constexpr float cx_OutDuration = 1.f;	// 退場の長さ(秒)

	inline constexpr Float3 cx_StartPosOut = Float3(0.0f, 0.0f, 0.0f);

	inline constexpr float cx_StartTextLayer = 400.0f;
	inline constexpr float cx_TextScale = 0.25f;

	inline constexpr float FONT_SIZE = SCREEN_HEIGHT * cx_TextScale;
	inline constexpr Float3 FONT_OFFSET = Float3(FONT_SIZE * 0.75f, 0.f, 0.f);

	inline constexpr float TEXT_RATE = 0.75f;
	inline constexpr Float3 TEXT_SCALE = Float3(FONT_SIZE * 3.f, FONT_SIZE, 1.f) * TEXT_RATE;
	inline constexpr Float3 TEXT_OFFSET = Float3(0.f, TEXT_SCALE.y * std::clamp(1.f - TEXT_RATE, 0.f, 1.f), 0.f);
}

PhaseChangeController::PhaseChangeController(_In_ const String& In_Name)
	: UIController(In_Name, cx_InDuration, cx_OutDuration, 0.0f), m_PhaseText(nullptr), m_PhaseNum(nullptr), m_Background(nullptr)
	, m_CBuffer(std::make_shared<CBuffer<Float4>>(10U, Float4::Zero()))
	, m_IsNeedTransition(false)
{
}

PhaseChangeController::~PhaseChangeController()
{
}

void PhaseChangeController::Init()
{
	TextureKey phaseTextTex(U"UI/Stage/phase_text.png");
	TextureKey phaseNumTex(U"UI/Stage/phase_num.png");
	TextureKey speedLineTex(U"UI/speed_line.png");

	auto Scene = SceneController::GetInstance().GetCurrentScene();

	auto BackGround = Scene->CreateGameObject<GameObject>(U"PhaseChangeBG", Float3::Zero(), Float3::Zero(), SCREEN_SIZE3);
	auto Text = Scene->CreateGameObject<GameObject>(U"PhaseChangeText", Float3::Zero(), Float3::Zero(), TEXT_SCALE);
	auto Num = Scene->CreateGameObject<GameObject>(U"PhaseChangeNum", Float3::Zero(), Float3::Zero(), Float3(FONT_SIZE, FONT_SIZE, 0.f));

	m_Background = BackGround->AddComponent<RectComponent>(U"Rect", static_cast<uint>(cx_StartTextLayer), LayerGroup_UI, TextureKey::Empty(), ColorF(0.2f, 0.2f, 0.2f, 0.5f));

	m_PhaseText = Text->AddComponent<RectComponent>(U"Rect", static_cast<uint>(cx_StartTextLayer) + 1U, LayerGroup_UI, phaseTextTex, Palette::White);
	m_PhaseText->ChangeLayer(static_cast<uint>(cx_StartTextLayer));

	// スピード線
	auto obj = Scene->CreateGameObject<GameObject>(U"Phase Change Speed Line", Float3(-(SCREEN_WIDTH * 2.f), 0.f, 0.f), Float3::Zero(), Float3(SCREEN_WIDTH * 3.f, SCREEN_HEIGHT, 0.f));
	m_SpeedLine = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Transition, speedLineTex, Palette::White);

	m_PhaseNum = Num->AddComponent<RectComponent>(U"Rect", static_cast<uint>(cx_StartTextLayer) + 1U, LayerGroup_UI, phaseNumTex, Palette::White);
	m_PhaseNum->ChangeLayer(static_cast<uint>(cx_StartTextLayer));
	m_PhaseNum->ChangeShader(U"ChangeUV");

	Num->SetCallCBufferFunc([this]() { this->SendScopedCBuffer(); });
}

void PhaseChangeController::SendScopedCBuffer() const
{
	m_CBuffer->SendPS();
}

void PhaseChangeController::SetPhaseParam(_In_ int currentPhase, _In_ int maxPhase)
{
	const float MIN_U = static_cast<float>(currentPhase) / static_cast<float>(maxPhase);
	const float MAX_U = MIN_U + 1.f / maxPhase;

	m_CBuffer->Update(Float4(MAX_U, 1.f, MIN_U, 0.f));

	m_IsNeedTransition = !currentPhase;
}





void PhaseChangeController::InUpdate()
{
	float Rate = GetRate();
	float Ease = static_cast<float>(Ease::OutCirc(Rate));

	auto TitleObj = m_PhaseText->GetGameObject();
	auto NumObj = m_PhaseNum->GetGameObject();
	auto spdObj = m_SpeedLine->GetGameObject();
	const Float3 FROM_POS(SCREEN_WIDTH, 0.f, 0.f);
	const Float3 TO_POS = Float3(-(SCREEN_WIDTH * 2.f), 0.f, 0.f);

	TitleObj->SetPosition(FROM_POS.lerp(cx_StartPosOut, Ease) - FONT_OFFSET + TEXT_OFFSET);
	NumObj->SetPosition(FROM_POS.lerp(cx_StartPosOut, Ease) + FONT_OFFSET);

	// 初回はトランジションも
	if (m_IsNeedTransition)
		spdObj->SetPosition(Float3::Zero().lerp(TO_POS, (Rate * 3.f)));

	// 終了処理
	if (IsFinished())
	{
		TitleObj->SetPosition(cx_StartPosOut - FONT_OFFSET + TEXT_OFFSET);
		NumObj->SetPosition(cx_StartPosOut + FONT_OFFSET);
		spdObj->SetPosition(TO_POS);
	}
}





void PhaseChangeController::OutUpdate()
{
	float Rate = GetRate();
	float Ease = static_cast<float>(Ease::InBack(Rate));

	auto TitleObj = m_PhaseText->GetGameObject();
	auto NumObj = m_PhaseNum->GetGameObject();

	const Float3 TO_POS(-SCREEN_WIDTH, 0.f, 0.f);

	TitleObj->SetPosition(cx_StartPosOut.lerp(TO_POS, Ease) - FONT_OFFSET + TEXT_OFFSET);
	NumObj->SetPosition(cx_StartPosOut.lerp(TO_POS, Ease) + FONT_OFFSET);
	m_Background->ChangeColor(ColorF(0.2f, 0.2f, 0.2f, std::max(0.5f - Rate * 0.5f, 0.0f)));

	// 終了処理
	if (IsFinished())
	{
		m_PhaseText->SetActive(false);
		m_PhaseNum->SetActive(false);
		m_Background->SetActive(false);
		m_PhaseText->GetGameObject()->Destroy();
		m_PhaseNum->GetGameObject()->Destroy();
		m_Background->GetGameObject()->Destroy();

		this->Destroy();
		GameManager::GetInstance().ChangeGameState(GameState::InGame);
	}
}





// ======================================================================================================================================================
//  [◆]
// ======================================================================================================================================================
void PhaseChangeController::Destroy()
{
	m_SpeedLine->GetGameObject()->Destroy();
	m_Background->GetGameObject()->Destroy();
	m_PhaseNum->GetGameObject()->Destroy();
	m_PhaseText->GetGameObject()->Destroy();
	UIController::Destroy();
}
