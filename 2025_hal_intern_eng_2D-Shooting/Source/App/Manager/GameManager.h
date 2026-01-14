/*+===================================================================
	File: GameManager.h
	Summary: ゲームの管理クラス
	Author: 青木雄一郎
	Date: 2025/10/09
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include <Singleton.h>

// ===========================
//  前方宣言
// ===========================
class EnemySpawner;
class RectComponent;
class ForeGroundSpawner;
class BulletPoolObj;

// ===========================
//  定数
// ===========================
namespace
{
	inline constexpr int cx_VerticalDivNum = 18;
	inline constexpr int cx_HorizontalDivNum = 66;
	inline constexpr float cx_SpawnInterval = 5.0f; // 敵の出現間隔(秒)
}

// ===========================
//  列挙型
// ===========================
enum class GameState : unsigned int
{
	Start,
	InGame,
	Pause,
	PhaseChange,
	GameClear,
	GameOver,
	End,
};

class GameManager : public Singleton<GameManager>
{
	friend class Singleton<GameManager>;
public:

	void ChangeNextStage() noexcept;

	void ChangeToTitle() noexcept;

	void CallAsyncDataSave() noexcept;

	void WaitDataSaveComplete() noexcept;

	inline GameState GetGameState() const { return m_GameState; }
	void ChangeGameState(_In_ const GameState In_State);

	/// @brief 敵の出現率を設定します。
	/// @param In_Rate 設定する敵の出現率（float型）。
	/// @details スポナーが存在する場合はスポーン率を更新します。
	void SetEnemySpawnRate(_In_ const float In_Rate) noexcept;

	/**
	* @brief 現在のフェーズの取得
	* @return 現在のフェーズ
	*/
	int GetNowPhase() const;

	/// @brief ゲームマネージャーの状態をリセットします。
	void Reset() noexcept;

	bool GetIsInGame() const noexcept { return m_GameState == GameState::InGame; }

	/// @brief ゲームクリア状態が終了したかどうかを確認します。
	void CheckGameClear() noexcept;


	void __AllBulletDestroy() noexcept;

	void __AllEnemyDestroy() noexcept;

	bool __ChangePreviousStage() noexcept;

	void __AddCurrentStageDataToGameData() noexcept;

private:
	GameManager();
	virtual ~GameManager();

	void LoadStageData(_In_ const int In_Stage) noexcept;

	void DataSave(); // データセーブ

private:
	GameState m_GameState;
	EnemySpawner* m_EnemySpawner;
	ForeGroundSpawner* m_ForeGroundSpawner;
	BulletPoolObj* m_BulletPoolObj;
	float m_EnemySpawnRate;
	bool m_OnceFlag;
	std::future<void> m_DataSaveFuture;
	std::array<std::array<int, cx_HorizontalDivNum>, cx_VerticalDivNum> m_StageDataArray;
};
