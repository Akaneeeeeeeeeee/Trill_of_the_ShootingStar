/*+===================================================================
	File: SceneTitle.cpp
	Summary: タイトルシーン
	Author: 青木雄一郎 & 庄司 一路
	Date: 2025/10/03
===================================================================+*/
#include "SceneController.h"
#include "SceneTitle.h"
#include "SceneStage1.h"
#include "SceneStage2.h"
#include "GameDataManager.h"
#include "GameManager.h"
#include "SoundManager.h"

#include "EventSystem.h"
#include "ButtonTutorial.h"
#include "Button.h"
#include "RectComponent.h"
#include "Text.h"

#include "KeyConfig.h"
#include "Times.h"

namespace
{
	constexpr float FADE_IN_DURATION = 1.f;
	constexpr float FADE_OUT_DURATION = 0.5f;
	constexpr float TITLE_POS_Y = -100.f;

	GameObject* ButtonObj;
	Button* button;
	Text* title;
	RectComponent* fadeBuffer;
	RectComponent* speedLine;

	float currentTime = 0.f;
	float floatTime = 0.f;
	bool isSceneChanged = false;
	bool isContinue;

}

SceneTitle::SceneTitle()
{
}

SceneTitle::~SceneTitle()
{
}

void SceneTitle::Init()
{
	// ゲームデータの読み込みを非同期で開始
	auto& gdm = GameDataManager::GetInstance();
	auto future = std::async(std::launch::async, [&gdm]() { gdm.LoadGameData(); });
	SceneController::GetInstance().GetCurrentScene()->SetBackColor(ColorF(0.f, 0.1f, 0.3f));

	// 流星のトリル
	auto obj = CreateGameObject<GameObject>(U"title", Float3(0.f, TITLE_POS_Y, 0.f), Float3::Zero(), Float3(500.f, 500.f, 1.f));
	title = obj->AddComponent<Text>(U"Text", U"流星のトリル", Font(100, U"Assets/Fonts/GenEiKiwamiGo.ttf"), 30U);

	// はじめから
	ButtonObj = CreateGameObject<GameObject>(U"button1", Float3(0.f, 100.f, 0.f), Float3::Zero(), Button::DEFAULT_SIZE);
	auto StartLambda = [this]() {  if (isSceneChanged) return; currentTime = 0.f; isSceneChanged = true; isContinue = false; };
	button = ButtonObj->AddComponent<Button>(U"Button", U"初めから",StartLambda);

	// つづきから
	auto obj1 = CreateGameObject<GameObject>(U"button2", Float3(0.f, 200.f, 0.f), Float3::Zero(), Button::DEFAULT_SIZE);
	auto ContinueLambda = [this]() { if (isSceneChanged) return; currentTime = 0.f; isSceneChanged = true; isContinue = true; };
	auto button2 = obj1->AddComponent<Button>(U"Button", U"続きから", ContinueLambda);

	button->SetBeside(button2, Button::Side::Down);
	button->SetBeside(button2, Button::Side::Up);
	button2->SetBeside(button, Button::Side::Down);
	button2->SetBeside(button, Button::Side::Up);

	// フェード用の図形
	ButtonObj = CreateGameObject<GameObject>(U"Fade");
	ButtonObj->SetScale(SCREEN_SIZE3);
	fadeBuffer = ButtonObj->AddComponent<RectComponent>(U"Rect", 1U, LayerGroup_Transition);
	fadeBuffer->ChangeColor(Palette::Black);

	// スピード線
	obj1 = CreateGameObject<GameObject>(U"SpeedLine", Float3((SCREEN_WIDTH * 2.f), 0.f, 0.f), Float3::Zero(), Float3(SCREEN_WIDTH * 3.f, SCREEN_HEIGHT, 0.f));
	speedLine = obj1->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Transition, TextureKey(U"UI/speed_line.png"));

	// ボタンチュートリアル
	const auto& tutorial = CreateGameObject<ButtonTutorial>(IconType::B2, U"決定");
	tutorial->Set(IconType::DPadV, U"選択");

	currentTime = 0.f;
	isSceneChanged = false;

	// 非同期での読み込み完了を待機
	future.get();

	SoundManager::GetInstance().PlaySound(SoundName::BGM::TitleBGM);
}

void SceneTitle::Uninit()
{
}

void SceneTitle::Update()
{
	FadeIn();
	FadeOut();

	Float3 pos = title->GetGameObject()->GetPosition();
	pos.y = (std::sinf(floatTime) * 20.f) + TITLE_POS_Y;
	title->GetGameObject()->SetPosition(pos);

	floatTime += static_cast<float>(Times::DeltaTime());
}

void SceneTitle::LateUpdate()
{
}

void SceneTitle::Draw() const
{

}

void SceneTitle::FadeIn()
{
	if (isSceneChanged) return;
	if (currentTime >= FADE_IN_DURATION) return;

	// 進行度
	const float RATE = currentTime / FADE_IN_DURATION;

	fadeBuffer->ChangeColor(ColorF(0.f, 0.f, 0.f, (1.f - RATE)));

	// 時間の加算
	currentTime += static_cast<float>(Times::DeltaTime());

	// 終了処理
	if (currentTime >= FADE_IN_DURATION)
	{
		fadeBuffer->ChangeColor(COLOR_EMPTY);
		CreateGameObject<EventSystem>(button);
	}
}





// ======================================================================================================================================================
// フェードアウト [◆]
// ======================================================================================================================================================
void SceneTitle::FadeOut()
{
	if (!isSceneChanged) return;
	if (currentTime >= FADE_OUT_DURATION) return;

	const float RATE = currentTime / FADE_OUT_DURATION;		// 進行度
	const Float3 FROM_POS((SCREEN_WIDTH * 2.f), 0.f, 0.f);	// 初めの座標
	const Float3 TO_POS(0.f, 0.f, 0.f);	// 初めの座標

	speedLine->GetGameObject()->SetPosition(FROM_POS.lerp(TO_POS, RATE));

	// 時間の加算
	currentTime += static_cast<float>(Times::DeltaTime());

	// 終了処理
	if (currentTime >= FADE_OUT_DURATION)
	{
		speedLine->GetGameObject()->SetPosition(TO_POS);

		// 次シーン用のメソッドの呼び出し
		if (isContinue) ContinueMethod();
		else StartMethod();

		SoundManager::GetInstance().StopSound(SoundName::BGM::TitleBGM);
	}
}



void SceneTitle::StartMethod()
{
	// 新しいゲームデータを設定
	GameDataManager::GetInstance().SetNewGameData();
	// シーン切り替え
	SceneController::GetInstance().ChangeScene<SceneStage1>();
}

void SceneTitle::ContinueMethod()
{
	auto& gdm = GameDataManager::GetInstance();
	// シーン切り替え
	switch (gdm.GetCurrentStage())
	{
	case 0:
		SceneController::GetInstance().ChangeScene<SceneStage1>();
		break;
	case 1:
		SceneController::GetInstance().ChangeScene<SceneStage2>();
		break;
	default:
		OutputDebugStringA("error : SceneTitle::不正なステージ番号\n");
		break;
	}
}

void SceneTitle::ExitMethod()
{
	// ゲームの終了処理
	// 仮置きでSystemのExitを呼ぶ
	System::Exit();
}
