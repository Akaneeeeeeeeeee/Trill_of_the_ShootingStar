/*+===================================================================
	File: SceneStage2.cpp
	Summary: ステージ2シーン
	Author: 青木雄一郎
	Date: 2025/10/03
===================================================================+*/
#include "SceneStage2.h"

#include "GameManager.h"
#include "GameOverController.h"
#include "Player.h"
#include "WeakEnemy.h"
#include "NormalEnemy.h"
#include "StrongEnemy.h"
#include "BossEnemy.h"
#include "GameClearController.h"
#include "StageBG.h"
#include "SoundManager.h"
#include "KeyConfig.h"

SceneStage2::SceneStage2()
{
}
SceneStage2::~SceneStage2()
{
}
void SceneStage2::Init()
{
	GameManager::GetInstance().ChangeGameState(GameState::Start);

	CreateGameObject<StageBG>();

	SoundManager::GetInstance().PlaySound(SoundName::BGM::Stage2BGM);

	this->CreateGameObject<Player>(String(U"Player"), DEFAULT_PLAYER_SHOTMODE, Vector3D<float>(-200.0f, 0.0f, 0.0f));

	SetBackColor(Palette::Coral);
}
void SceneStage2::Uninit()
{
	SoundManager::GetInstance().StopSound(SoundName::BGM::Stage2BGM);
}
void SceneStage2::Update()
{
	// ゲーム開始演出中とフェーズチェンジ中は無敵
	const bool canControl = GameManager::GetInstance().GetIsInGame();
	KeyConfig::canShot = canControl;
	GameManager::GetInstance().CheckGameClear();
}
void SceneStage2::LateUpdate()
{
}
void SceneStage2::Draw() const
{
}





// ======================================================================================================================================================
// スポーン間隔の更新 [◆]
// ======================================================================================================================================================
void SceneStage2::UpdateSpawnInterval()
{
	auto& GM = GameManager::GetInstance();
	const GameState STATE = GM.GetGameState();

	if (STATE == GameState::PhaseChange || STATE == GameState::Start)
	{
		const int IDX = GM.GetNowPhase() - 1;
		const float INTERVAL[3] = { 1.f, 0.2f, 0.f };
		GM.SetEnemySpawnRate(INTERVAL[IDX]);
	}
}
