/*+===================================================================
	File: EnemySpawner.h
	Summary: 敵を出現させるスポナーオブジェクト
	Author: 青木雄一郎
	Date: 2025/10/09
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "GameObject.h"
#include "GameManager.h"
#include "BossHpBarController.h"

class EnemySpawner : public GameObject
{
public:
	EnemySpawner(const String& In_Name,
		const Vector3D<float>& In_Position = Vector3D<float>::Zero(),
		const Vector3D<float>& In_Rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& In_Scale = Vector3D<float>::One(),
		bool In_IsActive = true);
	~EnemySpawner();
	void Init() override;			// 初期化
	void Update() override;			// 更新
	void LateUpdate() override;		// 更新(後)
	void Draw() const override;		// 描画
	void Uninit() override;			// 終了

	inline int GetNowPhase() const { return m_NowPhase; }

	void SetPhaseNum(_In_ const int In_PhaseNum);

	void SetSpawnEnable(_In_ const bool In_Enable) { m_IsSpawnEnable = In_Enable; }

	void SetSpawnRate(_In_ const float In_Rate) { m_SpawnRate = In_Rate; }

	void SetStageDataArray(_In_ std::array<std::array<int, cx_HorizontalDivNum>, cx_VerticalDivNum>* In_Array) { m_StageDataArray = In_Array; }

	bool IsStageEnd() const noexcept { return m_IsStageEnd; }

private:

	void TryPhaseChange() noexcept; // フェーズ変更を試みる

	bool CheckEndStage() noexcept; // ステージ終了条件を満たしているか

private:
	int m_SpawnIndex;		// 出現させる敵のインデックス
	int m_NowHorizontalDiv; // 現在の横方向の区画
	int m_PhaseNum;			// フェーズ数
	int m_PhaseDivNum;		// フェーズの区画数
	int m_NowPhase;			// 現在のフェーズ

	float m_SpawnRate;		// 敵の出現間隔(秒)
	float m_SpawnTimer;		// 敵の出現タイマー
	bool m_IsSpawnEnable;	// 敵の出現が可能か
	bool m_IsStageEnd;		// ステージが終了したか
	std::array<std::array<int, cx_HorizontalDivNum>, cx_VerticalDivNum> *m_StageDataArray; // ステージデータ配列へのポインタ
	BossHpBarController* m_BossHpBarController;
};
