/*+===================================================================
	File: EnemySpawner.cpp
	Summary: 敵を出現させるスポナーオブジェクト
	Author: 青木雄一郎
	Date: 2025/10/09
===================================================================+*/

// ===========================
//  include
// ===========================
#include "EnemySpawner.h"
#include "WeakEnemy.h"
#include "StrongEnemy.h"
#include "NormalEnemy.h"
#include "BossEnemy.h"
#include "SceneController.h"
#include "GameManager.h"
#include "Times.h"
#include "Obstacles/Obstacle.h"
#include "GameDataManager.h"

EnemySpawner::EnemySpawner(const String& In_Name, const Vector3D<float>& In_Position, const Vector3D<float>& In_Rotation, const Vector3D<float>& In_Scale,bool In_IsActive)
	: GameObject(In_Name, In_Position, In_Rotation, In_Scale, In_IsActive)
	, m_NowHorizontalDiv(0), m_SpawnRate(1.0f), m_SpawnTimer(0.0f), m_IsSpawnEnable(false), m_SpawnIndex(0)
	, m_StageDataArray(nullptr)
	, m_PhaseNum(1), m_PhaseDivNum(cx_HorizontalDivNum), m_NowPhase(1)
	, m_IsStageEnd(false)
	, m_BossHpBarController(nullptr)
{
}

EnemySpawner::~EnemySpawner()
{
}

void EnemySpawner::Init()
{
	m_BossHpBarController = new BossHpBarController();
	m_BossHpBarController->SetScene(SceneController::GetInstance().GetCurrentScene());
}

void EnemySpawner::Update()
{
	// 出現が無効なら処理しない
	if (!m_IsSpawnEnable)
		return;

#ifdef _DEBUG
	if (KeyK.down())
	{
		GameManager::GetInstance().__AllEnemyDestroy();
	}
	if (KeyJ.down())
	{
		m_SpawnTimer += m_SpawnRate;
	}
#endif

	if (m_NowHorizontalDiv >= m_PhaseDivNum * m_NowPhase)
	{
		TryPhaseChange();
		return;
	}

	m_SpawnTimer += static_cast<float>(Times::DeltaTime());

	if (m_SpawnTimer >= m_SpawnRate)
	{
		// 敵を出現させる処理
		for (int i = 0; i < cx_VerticalDivNum; ++i)
		{
			// 配列外参照防止
			if(m_NowHorizontalDiv >= cx_HorizontalDivNum)
				break;

			// nullptrチェック
			if (m_StageDataArray == nullptr)
				break;

			int EnemyData = (*m_StageDataArray)[i][m_NowHorizontalDiv]; // 敵の種類
			int EnemyType = EnemyData / 10; // 敵のタイプ
			int MoveTypePara = EnemyData % 10; // 移動タイプ
			// 0なら出現しない
			if (EnemyData == 0)
				continue;
			float PlotHeight = SCREEN_HEIGHT / static_cast<float>(cx_VerticalDivNum); // 区画の高さ
			int Vertical = static_cast<int>((PlotHeight * i) - (PlotHeight * (cx_VerticalDivNum / 2))); // 出現位置のY座標

			int currentStage = GameDataManager::GetInstance().GetCurrentStage();

			switch (EnemyType)
			{
			case 1: // 弱い敵
				SceneController::GetInstance().GetCurrentScene()->CreateGameObject<WeakEnemy>(
					U"WeakEnemy" + ToString(m_SpawnIndex),
					currentStage, m_NowPhase,
					static_cast<EnemyBase::MoveType>(MoveTypePara),
					std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Single },
					Vector3D<float>(static_cast<float>(GetPosition2D().x), static_cast<float>(Vertical), 0.0f));
				break;
			case 2: // 普通の敵
				SceneController::GetInstance().GetCurrentScene()->CreateGameObject<NormalEnemy>(
					U"NormalEnemy" + ToString(m_SpawnIndex),
					currentStage, m_NowPhase,
					static_cast<EnemyBase::MoveType>(MoveTypePara),
					std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Wide },
					Vector3D<float>(static_cast<float>(GetPosition2D().x), static_cast<float>(Vertical), 0.0f));
				break;
			case 3: // 強い敵
				SceneController::GetInstance().GetCurrentScene()->CreateGameObject<StrongEnemy>(
					U"StrongEnemy" + ToString(m_SpawnIndex),
					currentStage, m_NowPhase,
					static_cast<EnemyBase::MoveType>(MoveTypePara),
					std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Circle },
					Vector3D<float>(static_cast<float>(GetPosition2D().x), static_cast<float>(Vertical), 0.0f));
				break;
			case 4: // ボス敵
			{
				auto obj = SceneController::GetInstance().GetCurrentScene()->CreateGameObject<BossEnemy>(
					U"BossEnemy" + ToString(m_SpawnIndex),
					currentStage, m_NowPhase,
					BossEnemy::MoveType::Linear,
					std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Spiral, Actor::ShotMode::Laser },
					Vector3D<float>(static_cast<float>(GetPosition2D().x), static_cast<float>(Vertical), 0.0f));
				auto HpBar = m_BossHpBarController->CreateBossHpBar();
				obj->SetHealthBar(HpBar);
			}
				break;
			case 5:	// 障害物
			{
				SceneController::GetInstance().GetCurrentScene()->CreateGameObject<Obstacle>(
					U"Obstacle" + ToString(m_SpawnIndex),
					EnemyBase::MoveType::Linear,
					DEFAULT_ENEMY_SPEED, DEFAULT_ENEMY_ATK,
					Vector3(static_cast<float>(GetPosition2D().x), static_cast<float>(Vertical), 0.0f));
			}
			break;
			}
			++m_SpawnIndex; // インデックスを増やす
		}
		m_SpawnTimer = 0.0f; // タイマーをリセット
		++m_NowHorizontalDiv;
	}
}

void EnemySpawner::LateUpdate()
{
}

void EnemySpawner::Draw() const
{
}

void EnemySpawner::Uninit()
{
	delete m_BossHpBarController;
	m_BossHpBarController = nullptr;
}

void EnemySpawner::SetPhaseNum(_In_ const int In_PhaseNum)
{
	m_PhaseNum = In_PhaseNum;
	if (m_PhaseNum <= 0)
		m_PhaseNum = 1;
	m_PhaseDivNum = cx_HorizontalDivNum / m_PhaseNum;
	if (m_PhaseDivNum <= 0)
		m_PhaseDivNum = 1;
	m_NowPhase = 1;
}

void EnemySpawner::TryPhaseChange() noexcept
{
	auto scene = SceneController::GetInstance().GetCurrentScene();

	auto enemy = scene->FindGameObjectOfContainsName<EnemyBase>(U"Enemy");
	auto obstacle = scene->FindGameObjectOfContainsName<Obstacle>(U"Obstacle");

	if (enemy == nullptr && obstacle == nullptr)
	{
		++m_NowPhase;

		if(!CheckEndStage())
		{
			GameManager::GetInstance().ChangeGameState(GameState::PhaseChange);
		}
	}
}

bool EnemySpawner::CheckEndStage() noexcept
{
	if (m_NowPhase > m_PhaseNum)
	{
		m_IsSpawnEnable = false;
		m_IsStageEnd = true;
		return true;
	}
	return false;
}
