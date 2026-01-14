/*+===================================================================
	File: SceneStart.cpp
	Summary:スタートシーン
	Author: 青木雄一郎
	Date: 2025/10/03
===================================================================+*/
#include "SceneStart.h"
#include "SceneController.h"
#include "SceneTitle.h"
#include "SoundManager.h"

#include "RectComponent.h"
#include "Easing.h"
#include "KeyConfig.h"
#include "Times.h"

namespace
{
	constexpr float SCENE_TIME = 6.f;
	constexpr float FADE_IN_DURATION = 2.f;
	constexpr float FADE_OUT_DURATION = 2.f;

	RectComponent* logo = nullptr;
	RectComponent* fadeBuffer = nullptr;

	float currentTime = 0.f;
	uint phase = 0U;
}

SceneStart::SceneStart()
{
}
SceneStart::~SceneStart()
{
}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void SceneStart::Init()
{
	m_SoundLoadFuture = std::async(std::launch::async, &SceneStart::SoundLoadProcess, this);

	TextureKey logoTexture(U"UI/logo.png");

	SceneController::GetInstance().GetCurrentScene()->SetBackColor(Palette::White);

	auto obj = CreateGameObject<GameObject>(U"Logo");
	obj->SetScale(Float3::One() * 500.f);
	logo = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_Midground, logoTexture);

	obj = CreateGameObject<GameObject>(U"Fade");
	obj->SetScale(SCREEN_SIZE3);
	fadeBuffer = obj->AddComponent<RectComponent>(U"Rect", 1U);
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void SceneStart::Update()
{
	// 演出スキップ
	auto lambda = [](const auto& key) { return key.up(); };
	const bool IsAnyKey = Keyboard::GetAllInputs().any(lambda);
	const bool IsAnyButron = KeyConfig::CS::IsAnyButton();
	if ((IsAnyKey || IsAnyButron) && phase < 2U)
		phase = 2U;

	// すてーとましーん
	PhaseUpdate();
}



void SceneStart::LateUpdate()
{
}



void SceneStart::Draw() const
{
}





// ======================================================================================================================================================
// 終了処理 [◆]
// ======================================================================================================================================================
void SceneStart::Uninit()
{
	Textures::Preload();
}






// ======================================================================================================================================================
// ステートマシーン [◆]
// ======================================================================================================================================================
void SceneStart::PhaseUpdate()
{
	// 進行度
	float rate = 0.f;



	switch (phase)
	{
		// 入場
	case 0U:
	{
		rate = currentTime / FADE_IN_DURATION;
		float ease = static_cast<float>(Ease::InCirc(rate));
		fadeBuffer->ChangeColor(ColorF(1.f, 1.f, 1.f, (1.f - ease)));
	}
	break;



	// 停滞
	case 1U:
	{
		const float IDLE_TIME = SCENE_TIME - (FADE_IN_DURATION + FADE_OUT_DURATION);
		rate = currentTime / IDLE_TIME;
	}
	break;



	// 退場
	case 2U:
	{
		rate = currentTime / FADE_OUT_DURATION;
		fadeBuffer->ChangeColor(ColorF(0.f, 0.f, 0.f, rate * 1.15f));
	}
	break;
	}



	// 時間の加算
	currentTime += static_cast<float>(Times::DeltaTime());

	// 終了処理
	if (rate >= 1.f)
	{
		if (m_SoundLoadFuture.valid())
		{
			m_SoundLoadFuture.get();
			SoundVolumeSetUp();
		}

		phase++;
		currentTime = 0.f;

		// 退場終わったらタイトルへ！
		if (phase > 2U)
			SceneController::GetInstance().ChangeScene<SceneTitle>();
	}
}

void SceneStart::SoundLoadProcess()
{
	auto& Sound = SoundManager::GetInstance();
	// BGM読み込み
	Sound.CreateSound(SoundName::BGM::TitleBGM, U"Assets/Sound/BGM/BGM_Title.mp3", true, true);
	Sound.CreateSound(SoundName::BGM::Stage1BGM, U"Assets/Sound/BGM/BGM_Stage1.mp3", true, true);
	Sound.CreateSound(SoundName::BGM::Stage2BGM, U"Assets/Sound/BGM/BGM_Stage1.mp3", true, true);

	// SE読み込み
	Sound.CreateSound(SoundName::SE::StageClear, U"Assets/Sound/SE/SE_StageClear.mp3");
	Sound.CreateSound(SoundName::SE::GameOver, U"Assets/Sound/SE/SE_GameOver.mp3");
	Sound.CreateSound(SoundName::SE::MoveCursor, U"Assets/Sound/SE/SE_CursorMove.mp3");
	Sound.CreateSound(SoundName::SE::Select, U"Assets/Sound/SE/SE_Select.mp3");
	Sound.CreateSound(SoundName::SE::Cancel, U"Assets/Sound/SE/SE_Cancel.mp3");
	Sound.CreateSound(SoundName::SE::Healing, U"Assets/Sound/SE/SE_Healing.mp3");
	Sound.CreateSound(SoundName::SE::PowerUp, U"Assets/Sound/SE/SE_PowerUp.mp3");
	Sound.CreateSound(SoundName::SE::DefenseUp, U"Assets/Sound/SE/SE_DefUp");
	Sound.CreateSound(SoundName::SE::LifeUp, U"Assets/Sound/SE/SE_LifeUp.mp3");
	Sound.CreateSound(SoundName::SE::Hit, U"Assets/Sound/SE/SE_Hit.mp3");
	Sound.CreateSound(SoundName::SE::Explosion, U"Assets/Sound/SE/SE_Explosion.mp3");
	Sound.CreateSound(SoundName::SE::ChangeShotMode, U"Assets/Sound/SE/SE_ChangeShotMode.mp3");
	Sound.CreateSound(SoundName::SE::SingleShot, U"Assets/Sound/SE/SE_SingleShot.mp3");
	Sound.CreateSound(SoundName::SE::LaserShot, U"Assets/Sound/SE/SE_LaserShot.mp3");


}

void SceneStart::SoundVolumeSetUp()
{
	auto& Sound = SoundManager::GetInstance();
	// ボリューム設定
	Sound.SetVolume(SoundName::BGM::TitleBGM, 0.5f);
	Sound.SetVolume(SoundName::BGM::Stage1BGM, 0.7f);
	Sound.SetVolume(SoundName::BGM::Stage2BGM, 0.5f);
	Sound.SetVolume(SoundName::SE::SingleShot, 0.1f);
}
