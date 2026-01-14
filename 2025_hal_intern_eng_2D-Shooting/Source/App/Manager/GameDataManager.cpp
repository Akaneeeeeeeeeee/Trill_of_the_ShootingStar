/*+===================================================================
	File: GameDataManager.cpp
	Summary: ゲームデータの管理クラス
	Author: 青木雄一郎
	Date: 2025/10/08
===================================================================+*/

// ===========================
//  include
// ===========================
#include "GameDataManager.h"
#include "FileAccesser.h"
#include "Player.h"
#include <Windows.h>

// ===========================
//  定数
// ===========================
namespace
{
	const std::string SaveFilePath = "Assets/SaveData/SaveData.csv"; // セーブデータのファイルパス

	// プレイヤーの初期パラメータ
	constexpr int InitialPlayerLife = DEFAULT_LIFESTOCK_AMOUNT;
	constexpr float InitialPlayerHP = DEFAULT_MAXHEALTH;
	constexpr float InitialPlayerAttackDamage = DEFAULT_ATK;
	constexpr float InitialPlayerDefense = DEFAULT_DEF;
	const std::array<int,static_cast<int>(Actor::ShotMode::MODE_MAX)> InitialShotLevels =
	{
		0, // Single
		0, // Wide
		0, // Circle
		0, // Spiral
		0  // Laser
	};
#ifdef _DEBUG
	const std::vector<std::pair<Actor::ShotMode,int>> InitialPlayerShotModes =
	{
		std::make_pair(Actor::ShotMode::Single, 0),
		std::make_pair(Actor::ShotMode::Wide, 0),
		std::make_pair(Actor::ShotMode::Circle, 0),
		std::make_pair(Actor::ShotMode::Spiral, 0),
		std::make_pair(Actor::ShotMode::Laser, 0)
	};
#else
	const std::vector<std::pair<Actor::ShotMode,int>> InitialPlayerShotModes =
	{
		std::make_pair(Actor::ShotMode::Single, 0)
	};
#endif
	// ステージ情報
	constexpr int InitialCurrentStage = 0;
	constexpr int MaxStageNum = 2; // 最大ステージ数
	// ゲームクリアフラグの初期値
	constexpr bool InitialIsGameCleared = false;
}

void GameDataManager::SetNewGameData()
{
	AccessData data;
	data.SetFilePath(SaveFilePath);

	// セーブデータの初期化
	InitializeSaveData();

	// セーブデータをAccessDataにセット
	data.SetSaveData(
		m_SaveData.PlayerLife,
		m_SaveData.PlayerHP,
		m_SaveData.PlayerAttackDamage,
		m_SaveData.PlayerDefense,
		m_SaveData.CurrentStage,
		m_SaveData.MaxStageNum,
		m_SaveData.IsGameCleared
	);

	// 初期値をセーブ
	if (FileAccesser::SaveLoad(data))
	{
		// 保存成功
		OutputDebugStringA("セーブ成功\n");
		return;
	}

	// 保存失敗
	OutputDebugStringA("error : セーブに失敗しました\n");
}

void GameDataManager::LoadGameData()
{
	AccessData data;
	data.SetFilePath(SaveFilePath);

	std::vector<int> ShotData;

	if (FileAccesser::SaveLoad(data))
	{
		// 読み込み成功
		data.GetSaveData(
			&m_SaveData.PlayerLife,
			&m_SaveData.PlayerHP,
			&m_SaveData.PlayerAttackDamage,
			&m_SaveData.PlayerDefense,
			&ShotData,
			&m_SaveData.CurrentStage,
			&m_SaveData.MaxStageNum,
			&m_SaveData.IsGameCleared
		);
		// 射撃モードとレベルのペアリストを復元
		RestoreShotData(ShotData);

		OutputDebugStringA("セーブデータの読み込みに成功しました\n");
		return;
	}

	// 読み込み失敗
	OutputDebugStringA("error : セーブデータの読み込みに失敗しました\n");
}

void GameDataManager::ResetShotModesLevel() noexcept
{
	for (auto& itr : m_SaveData.PlayerShotModes)
	{
		itr.second = InitialShotLevels[static_cast<int>(itr.first)]; // レベルを初期値にリセット
	}
}

void GameDataManager::SetSaveData(const GameSaveData& In_Data)
{
	m_SaveData = In_Data; // セーブデータをセット
}

void GameDataManager::Save()
{
	std::vector<int> ShotData;
	// 射撃モードとレベルのペアリストを作成
	ShotData = MakeShotData();

	AccessData data;
	data.SetFilePath(SaveFilePath);
	// セーブデータをAccessDataにセット
	data.SetSaveData(
		m_SaveData.PlayerLife,
		m_SaveData.PlayerHP,
		m_SaveData.PlayerAttackDamage,
		m_SaveData.PlayerDefense,
		ShotData,
		m_SaveData.CurrentStage,
		m_SaveData.MaxStageNum,
		m_SaveData.IsGameCleared
	);
	// セーブ
	if (FileAccesser::SaveLoad(data))
	{
		// 保存成功
		OutputDebugStringA("セーブ成功\n");
		return;
	}
	// 保存失敗
	OutputDebugStringA("error : セーブに失敗しました\n");
}

GameDataManager::GameDataManager()
	: m_SaveData()
{
	InitializeSaveData();
}

GameDataManager::~GameDataManager()
{
}

void GameDataManager::InitializeSaveData()
{
	// セーブデータの初期化
	m_SaveData.PlayerLife = InitialPlayerLife;
	m_SaveData.PlayerHP = InitialPlayerHP;
	m_SaveData.PlayerAttackDamage = InitialPlayerAttackDamage;
	m_SaveData.PlayerDefense = InitialPlayerDefense;
	m_SaveData.CurrentStage = InitialCurrentStage;
	m_SaveData.MaxStageNum = MaxStageNum;
	m_SaveData.IsGameCleared = InitialIsGameCleared;
	m_SaveData.PlayerShotModes = InitialPlayerShotModes;
}

void GameDataManager::RestoreShotData(_In_ const std::vector<int>& In_ShotData)
{
	// 射撃モードとレベルのペアリストを復元
	m_SaveData.PlayerShotModes.clear();
	for (auto& itr : In_ShotData)
	{
		Actor::ShotMode Mode = static_cast<Actor::ShotMode>(itr % 10);
		int Level = itr / 10;
		m_SaveData.PlayerShotModes.push_back(std::make_pair(Mode, Level));
	}
}

std::vector<int> GameDataManager::MakeShotData() const
{
	std::vector<int> ShotData;

	for (const auto& itr : m_SaveData.PlayerShotModes)
	{
		int ModeValue = static_cast<int>(itr.first);
		int LevelValue = itr.second;
		int Data = LevelValue * 10 + ModeValue;
		ShotData.push_back(Data);
	}

	return ShotData;
}
