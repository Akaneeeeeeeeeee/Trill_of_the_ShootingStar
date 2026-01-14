/*+===================================================================
	File: SceneStage1.cpp
	Summary: ステージ1シーン
	Author: 青木雄一郎
	Date: 2025/10/06
===================================================================+*/

// ===========================
//  include
// ===========================
#include "SceneStage1.h"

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

SceneStage1::SceneStage1()
{
}
SceneStage1::~SceneStage1()
{
}
void SceneStage1::Init()
{
	GameManager::GetInstance().ChangeGameState(GameState::Start);

	CreateGameObject<StageBG>();

	SoundManager::GetInstance().PlaySound(SoundName::BGM::Stage1BGM);

	this->CreateGameObject<Player>(String(U"Player"), DEFAULT_PLAYER_SHOTMODE, Vector3D<float>(-200.0f, 0.0f, 0.0f));

	SetBackColor(Palette::Coral);
}
void SceneStage1::Uninit()
{
	SoundManager::GetInstance().StopSound(SoundName::BGM::Stage1BGM);
}
void SceneStage1::Update()
{
	// ゲーム開始演出中とフェーズチェンジ中は無敵
	const bool canControl = GameManager::GetInstance().GetIsInGame();
	KeyConfig::canShot = canControl;

	UpdateSpawnInterval();

	GameManager::GetInstance().CheckGameClear();
}
void SceneStage1::LateUpdate()
{
}
void SceneStage1::Draw() const
{
}





// ======================================================================================================================================================
// スポーン間隔の更新 [◆]
// ======================================================================================================================================================
void SceneStage1::UpdateSpawnInterval()
{
	auto& GM = GameManager::GetInstance();
	const GameState STATE = GM.GetGameState();

	if (STATE == GameState::PhaseChange || STATE == GameState::Start)
	{
		const int IDX = GM.GetNowPhase() - 1;
		const float INTERVAL[3] = { 2.8f, 2.5f, 3.5f };
		GM.SetEnemySpawnRate(INTERVAL[IDX]);
	}
}
