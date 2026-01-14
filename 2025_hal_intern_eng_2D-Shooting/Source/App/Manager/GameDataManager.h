/*+===================================================================
	File: GameDataManager.h
	Summary: ゲームデータの管理クラス
	Author: 青木雄一郎
	Date: 2025/10/08
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include <Siv3D.hpp>
#include "Singleton.h"
#include "Actor.h"

struct GameSaveData
{
	// プレイヤーパラメータ
	int PlayerLife;
	float PlayerHP;
	float PlayerAttackDamage;
	float PlayerDefense;
	std::vector<std::pair<Actor::ShotMode, int>> PlayerShotModes; // プレイヤーの射撃モードとレベルのペアリスト
	// ステージ
	int CurrentStage;
	int MaxStageNum;
	// ゲームをクリアしたか
	bool IsGameCleared;
};

class GameDataManager : public Singleton<GameDataManager>
{
	friend class Singleton<GameDataManager>;
public:

	/// @brief 初期パラメータで新しいゲームデータを設定し、保存します。
	void SetNewGameData();
	/// @brief ゲームデータを読み込みます。
	void LoadGameData();

	const GameSaveData& GetSaveData() const { return m_SaveData; } // セーブデータの取得

	inline int GetMaxStageNum() const { return m_SaveData.MaxStageNum; } // 最大ステージ数の取得

	/// @brief プレイヤーのライフ値を取得します。
	/// @return 保存データから取得したプレイヤーのライフ値（int型）。
	inline int GetPlayerLife() const { return m_SaveData.PlayerLife; }
	/// @brief プレイヤーのHP（ヒットポイント）を取得します。
	/// @return プレイヤーの現在のHP値（float型）。
	inline float GetPlayerHP() const { return m_SaveData.PlayerHP; }
	/// @brief プレイヤーの攻撃ダメージを取得します。
	/// @return 保存データから取得したプレイヤーの攻撃ダメージ値（float型）。
	inline float GetPlayerAttackDamage() const { return m_SaveData.PlayerAttackDamage; }
	/// @brief プレイヤーの防御力を取得します。
	/// @return 保存データから取得したプレイヤーの防御力（float型）。
	inline float GetPlayerDefense() const { return m_SaveData.PlayerDefense; }
	/// @brief プレイヤーの射撃モードとレベルのペアリストを取得します。
	/// @return 保存データ内のプレイヤーの射撃モードとレベルのペアリストを返します。
	inline const std::vector<std::pair<Actor::ShotMode, int>>& GetPlayerShotModes() const { return m_SaveData.PlayerShotModes; } // プレイヤーの射撃モードとレベルのペアリストの取得

	/// @brief 現在のステージ番号を取得します。
	/// @return 保存データ内の現在のステージ番号を返します。
	inline int GetCurrentStage() const { return m_SaveData.CurrentStage; } // 現在のステージ番号の取得
	/// @brief ゲームがクリアされたかどうかを判定します。
	/// @return ゲームがクリアされていれば true、そうでなければ false を返します。
	inline bool GetIsGameCleared() const { return m_SaveData.IsGameCleared; } // ゲームクリア状態の取得

	void ResetShotModesLevel() noexcept;

	void SetSaveData(const GameSaveData& In_Data);

	/// @brief プレイヤーのライフ値を設定します。
	/// @param In_Life 設定するプレイヤーのライフ値。
	inline void SetPlayerLife(_In_ int In_Life) { m_SaveData.PlayerLife = In_Life; }
	/// @brief プレイヤーのHPを設定します。
	/// @param In_Hp 設定するHP値。
	inline void SetPlayerHP(_In_ float In_Hp) { m_SaveData.PlayerHP = In_Hp; }
	/// @brief プレイヤーの攻撃ダメージを設定します。
	/// @param In_Damage 設定する攻撃ダメージの値。
	inline void SetPlayerAttackDamage(_In_ float In_Damage) { m_SaveData.PlayerAttackDamage = In_Damage; }
	/// @brief プレイヤーの防御力を設定します。
	/// @param In_Def 設定する防御力の値。
	inline void SetPlayerDefense(_In_ float In_Def) { m_SaveData.PlayerDefense = In_Def; }

	inline void SetPlayerShotModes(_In_ Actor::ShotMode In_Mode, _In_ int In_Level)
	{
		// 既に存在するモードならレベルを更新、存在しないなら追加
		for(auto& itr : m_SaveData.PlayerShotModes)
		{
			if(itr.first == In_Mode)
			{
				itr.second = In_Level;
				return;
			}
		}
		m_SaveData.PlayerShotModes.push_back(std::make_pair(In_Mode, In_Level));
	}

	/// @brief 現在のステージ番号を設定します。
	/// @param In_Stage 設定するステージ番号。
	inline void SetCurrentStage(_In_ int In_Stage) { m_SaveData.CurrentStage = In_Stage; }

	/// @brief ゲームクリア状態を設定します。
	/// @param In_IsCleared ゲームがクリアされたかどうかを示す真偽値。
	inline void SetIsGameCleared(_In_ bool In_IsCleared) { m_SaveData.IsGameCleared = In_IsCleared; }

	/// @brief データを保存します。
	void Save();


private:
	GameDataManager();
	~GameDataManager();

	void InitializeSaveData();

	void RestoreShotData(_In_ const std::vector<int>& In_ShotData);

	std::vector<int> MakeShotData() const;

private:
	GameSaveData m_SaveData; // セーブデータ
};
