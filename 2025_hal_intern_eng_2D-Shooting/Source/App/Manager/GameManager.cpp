/*+===================================================================
	File: GameManager.cpp
	Summary: ゲームの管理クラス
	Author: 青木雄一郎
	Date: 2025/10/09
===================================================================+*/

// ===========================
//  include
// ===========================
#include "GameManager.h"
#include "GameDataManager.h"
#include "FileAccesser.h"
#include "SceneController.h"
#include "EnemySpawner.h"
#include "ForeGroundSpawner.h"
#include "GameObjects/UI/StageStartController.h"
#include "PhaseChangeController.h"
#include "GameClearController.h"
#include "GameOverController.h"
#include "PauseController.h"
#include "Player.h"
#include "EnemyBase.h"
#include "ButtonTutorial.h"
#include "Bullet/BulletPoolObj.h"
#include "Bullet/Bullet.h"
#include "KeyConfig.h"

// シーン
#include "Scenes/SceneTitle.h"
#include "Scenes/SceneStage1.h"
#include "Scenes/SceneStage2.h"

// ===========================
//  定数
// ===========================
namespace
{
	const std::string c_StageDataFilePath[] = { // ステージデータのファイルパス
		"Assets/StageData/StageData1.csv",
		"Assets/StageData/StageData2.csv"
	};

	constexpr float cx_SpawnerPosX = SCREEN_WIDTH * 0.6f; // スポナーのX座標

	constexpr int cx_PhaseNum = 3; // フェーズ数
	constexpr float cx_ForeGroundSpawnInterval = 3.0f; // 前景オブジェクトの出現間隔(秒)
}

void GameManager::ChangeNextStage() noexcept
{
	// ステージ番号の変更はクリアステートに入った時点で行っているため、そのまま取得する
	int NextStage = GameDataManager::GetInstance().GetCurrentStage();

	switch (NextStage)
	{
	case 0:
		SceneController::GetInstance().ChangeScene<SceneStage1>();
		break;
	case 1:
		SceneController::GetInstance().ChangeScene<SceneStage2>();
		break;
	}
}

void GameManager::ChangeToTitle() noexcept
{
	m_GameState = GameState::End;
	SceneController::GetInstance().ChangeScene<SceneTitle>();

	if (m_BulletPoolObj)
	{
		m_BulletPoolObj->Destroy();
		m_BulletPoolObj = nullptr;
	}
}

void GameManager::CallAsyncDataSave() noexcept
{
	if (m_DataSaveFuture.valid())
		return;

	m_DataSaveFuture = std::async(std::launch::async, &GameManager::DataSave, this);
}

void GameManager::WaitDataSaveComplete() noexcept
{
	if (m_DataSaveFuture.valid())
		m_DataSaveFuture.get();
}

void GameManager::ChangeGameState(_In_ const GameState In_State)
{
	// 初期化前にStart以外に変更しようとした場合は無視
	if (In_State != GameState::Start && m_OnceFlag == false)
		return;

	m_GameState = In_State;

	// ステート変更時の処理
	switch (m_GameState)
	{
	case GameState::Start:
		if(!m_BulletPoolObj)
		{
			// 弾プールオブジェクトの作成
			auto Scene = SceneController::GetInstance().GetCurrentScene();
			m_BulletPoolObj = Scene->CreateGameObject<BulletPoolObj>(U"BulletPoolObj");

			// ボタンチュートリアル
			const auto& tutorial = Scene->CreateGameObject<ButtonTutorial>(IconType::B2, U"攻撃/決定");
			tutorial->Set(IconType::X2, U"攻撃モード変更");
			tutorial->Set(IconType::LStick, U"移動");
			tutorial->Set(IconType::DPadNone, U"移動");
			tutorial->Set(IconType::Start1, U"ポーズ");
		}

		if (m_OnceFlag == false)
		{
			// ステージデータの読み込み
			LoadStageData(GameDataManager::GetInstance().GetCurrentStage());

			// ポーズ押せないようにする
			KeyConfig::canPause = false;

			// ゲーム開始時の処理
			auto Scene = SceneController::GetInstance().GetCurrentScene();
			m_EnemySpawner = Scene->CreateGameObject<EnemySpawner>(
				U"EnemySpawner", Vector3D<float>(cx_SpawnerPosX, 0.0f, 0.0f));
			m_EnemySpawner->SetSpawnEnable(false);
			m_EnemySpawner->SetSpawnRate(cx_SpawnInterval);
			m_EnemySpawner->SetStageDataArray(&m_StageDataArray);
			m_EnemySpawner->SetPhaseNum(cx_PhaseNum);

			m_ForeGroundSpawner = Scene->CreateGameObject<ForeGroundSpawner>(
				U"ForeGroundSpawner", Vector3D<float>(cx_SpawnerPosX,0.0f,0.0f));
			m_ForeGroundSpawner->SetSpawnInterval(cx_ForeGroundSpawnInterval);
			// ポーズコントローラーの作成
			Scene->CreateGameObject<PauseController>(U"PauseController");

			// 射撃モードのレベル初期化
			GameDataManager::GetInstance().ResetShotModesLevel();

			// ステージ開始処理
			auto Obj = Scene->CreateGameObject<PhaseChangeController>(U"PhaseChangeController");
			Obj->SetPhaseParam(m_EnemySpawner->GetNowPhase() - 1, cx_PhaseNum);
			Obj->PlayIn();// 入場開始
			m_OnceFlag = true;
		}
		break;
	case GameState::InGame:
		// ポーズ押せるようにする
		KeyConfig::canPause = true;

		m_EnemySpawner->SetSpawnEnable(true);
		m_ForeGroundSpawner->SetSpawnEnabled(true);
		break;
	case GameState::Pause:
		m_EnemySpawner->SetSpawnEnable(false);
		m_ForeGroundSpawner->SetSpawnEnabled(false);
		break;
	case GameState::PhaseChange:
	{
		// ポーズ押せないようにする
		KeyConfig::canPause = false;
		// フェーズチェンジ処理
		auto Scene = SceneController::GetInstance().GetCurrentScene();
		auto Obj = Scene->CreateGameObject<PhaseChangeController>(U"PhaseChangeController");
		Obj->SetPhaseParam(m_EnemySpawner->GetNowPhase() - 1, cx_PhaseNum);
		Obj->PlayIn();// 入場開始
		m_EnemySpawner->SetSpawnEnable(false);
		m_ForeGroundSpawner->SetSpawnEnabled(false);
		__AllBulletDestroy(); // 画面上の弾を全て消す
		m_BulletPoolObj->AllUnActive(); // プール内の弾を全て非アクティブ化
	}
		break;
	case GameState::GameClear:
	{
		// ポーズ押せないようにする
		KeyConfig::canPause = false;
		auto Scene = SceneController::GetInstance().GetCurrentScene();
		auto Obj = Scene->CreateGameObject<GameClearController>();
		__AddCurrentStageDataToGameData();
		Obj->PlayIn();// 入場開始
		m_EnemySpawner->SetSpawnEnable(false);
		m_ForeGroundSpawner->SetSpawnEnabled(false);
		ChangeGameState(GameState::End);
		SoundManager::GetInstance().StopAllSound();
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::StageClear);
		__AllBulletDestroy(); // 画面上の弾を全て消す
		// m_BulletPoolObj->AllUnActive(); // プール内の弾を全て非アクティブ化
	}
		break;
	case GameState::GameOver:
	{
		// ポーズ押せないようにする
		KeyConfig::canPause = false;
		auto Scene = SceneController::GetInstance().GetCurrentScene();
		auto Obj = Scene->CreateGameObject<GameOverController>();
		Obj->PlayIn();// 入場開始
		m_EnemySpawner->SetSpawnEnable(false);
		m_ForeGroundSpawner->SetSpawnEnabled(false);
		ChangeGameState(GameState::End);
		SoundManager::GetInstance().StopAllSound();
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::GameOver);
	}
		break;
	case GameState::End:
		Reset();
		break;

	default:
		break;
	}
}

void GameManager::SetEnemySpawnRate(_In_ const float In_Rate) noexcept
{
	m_EnemySpawnRate = In_Rate;
	// スポナーが存在する場合はスポーン率を更新
	if (m_EnemySpawner)
		m_EnemySpawner->SetSpawnRate(m_EnemySpawnRate);
}





// ======================================================================================================================================================
// 現在のフェーズの取得 [◆]
// ======================================================================================================================================================
int GameManager::GetNowPhase() const
{
	return m_EnemySpawner->GetNowPhase();
}

void GameManager::Reset() noexcept
{
	m_GameState = GameState::End;
	m_EnemySpawner = nullptr;
	m_ForeGroundSpawner = nullptr;
	m_EnemySpawnRate = cx_SpawnInterval;
	m_OnceFlag = false;
	m_StageDataArray.fill({}); // 配列を空にする
	m_BulletPoolObj = nullptr;
}

void GameManager::CheckGameClear() noexcept
{
	if (m_GameState != GameState::InGame)
		return;

	auto player = SceneController::GetInstance().GetCurrentScene()->GetGameObject<Player>(U"Player");
	bool IsGameEnd = m_EnemySpawner->IsStageEnd();

	if(player != nullptr && IsGameEnd)
		ChangeGameState(GameState::GameClear);
	else if(player == nullptr && !IsGameEnd)
		ChangeGameState(GameState::GameOver);
}

void GameManager::__AllBulletDestroy() noexcept
{
	auto scene = SceneController::GetInstance().GetCurrentScene();
	for (auto ptr = scene->FindGameObjectOfContainsName<Bullet>(U"Bullet"); ptr; ptr = scene->FindGameObjectOfContainsName<Bullet>(U"Bullet"))
		ptr->Destroy();
}

void GameManager::__AllEnemyDestroy() noexcept
{
	auto scene = SceneController::GetInstance().GetCurrentScene();
	for (auto ptr = scene->FindGameObjectOfContainsName<EnemyBase>(U"Enemy"); ptr; ptr = scene->FindGameObjectOfContainsName<EnemyBase>(U"Enemy"))
		ptr->Destroy();
}

bool GameManager::__ChangePreviousStage() noexcept
{
	// 現在のステージに応じてシーンを変更
	int StageNum = GameDataManager::GetInstance().GetCurrentStage();
	--StageNum;
	if (StageNum < 0)
		return false;

	GameDataManager::GetInstance().SetCurrentStage(StageNum);

	switch (StageNum)
	{
	case 0:
		SceneController::GetInstance().ChangeScene<SceneStage1>();
		break;
	case 1:
		SceneController::GetInstance().ChangeScene<SceneStage2>();
		break;
	}
	ChangeGameState(GameState::End);
	return true;
}

GameManager::GameManager()
	: m_GameState(GameState::End)
	, m_EnemySpawner(nullptr), m_EnemySpawnRate(cx_SpawnInterval), m_OnceFlag(false)
	, m_StageDataArray(), m_ForeGroundSpawner(nullptr), m_BulletPoolObj(nullptr)
{
}

GameManager::~GameManager()
{
	Reset();
}

void GameManager::__AddCurrentStageDataToGameData() noexcept
{
	// 現在のステージに応じてシーンを変更
	auto& Instance = GameDataManager::GetInstance();
	int NextStage = Instance.GetCurrentStage();
	++NextStage;
	if (NextStage >= Instance.GetMaxStageNum())
	{
		// 範囲外の場合はステージ1に戻す
		NextStage = 0;
		OutputDebugStringA("warning: GameManager::ChangeNextStage()でステージ番号がオーバーフローしています\n");
		return;
	}
	Instance.SetCurrentStage(NextStage);
}

void GameManager::LoadStageData(_In_ const int In_Stage) noexcept
{
	// 配列外参照チェック
	size_t ArrayCount = _countof(c_StageDataFilePath);
	if (In_Stage < 0 || In_Stage >= static_cast<int>(ArrayCount))
		return;

	AccessData data;
	data.SetFilePath(c_StageDataFilePath[In_Stage]);

	if (FileAccesser::SaveLoad(data))
	{
		int LineNum = data.GetLineNum();
		for (int i = 0; i < LineNum; ++i)
		{
			int DataNum = data.GetDataNumInLine(i);
			for (int j = 0; j < DataNum; ++j)
			{
				int CellData;
				data.GetSaveData(&CellData);
				m_StageDataArray[i][j] = CellData;
			}
		}
	}
}

void GameManager::DataSave()
{
	auto& DataManager = GameDataManager::GetInstance();
	auto player = SceneController::GetInstance().GetCurrentScene()->GetGameObject<Player>(U"Player");
	int CurrentStage = DataManager.GetCurrentStage();

	if(player != nullptr)
	{
		DataManager.SetCurrentStage(CurrentStage);
		DataManager.SetPlayerHP(DEFAULT_HEALTH);

		int LifeStock = player->GetLifeStock();
		float Health = DEFAULT_HEALTH;
		Health -= player->GetHealth()->GetCurrent();
		// 被ダメ０の場合は残機追加
		if (LifeStock == DataManager.GetPlayerLife() && Health <= 0.0f)
			++LifeStock;

		DataManager.SetPlayerLife(LifeStock);
		DataManager.SetPlayerAttackDamage(player->GetATK());
		DataManager.SetPlayerDefense(player->GetDEF());

		for(auto &itr : player->GetAllShotPatternData())
			DataManager.SetPlayerShotModes(itr.first, itr.second);
	}

	// 最終ステージをクリアしたらフラグを立てる
	if (CurrentStage >= DataManager.GetMaxStageNum())
	{
		DataManager.SetCurrentStage(0);
		DataManager.SetIsGameCleared(true);
	}

	DataManager.Save();
}
