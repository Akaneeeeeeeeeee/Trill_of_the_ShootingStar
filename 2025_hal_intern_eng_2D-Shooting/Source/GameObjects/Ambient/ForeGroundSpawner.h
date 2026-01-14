/*+===================================================================
	File: ForeGroundSpawner.h
	Summary: 前景オブジェクトを出現させるスポナーオブジェクト
	Author: 青木雄一郎
	Date: 2025/10/16
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "ForeGroundObject.h"
#include "RandomModule.h"

class ForeGroundSpawner : public GameObject
{
public:

	ForeGroundSpawner(const String& In_Name,
		const Vector3D<float>& In_Position = Vector3D<float>::Zero(),
		const Vector3D<float>& In_Rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& In_Scale = Vector3D<float>::One(),
		bool In_IsActive = true);
	~ForeGroundSpawner();
	void Update() override;

	bool GetSpawnEnabled() { return m_IsSpawnEnable; }
	void SetSpawnEnabled(_In_ bool In_Enable) { m_IsSpawnEnable = In_Enable; }

	void SetSpawnInterval(_In_ float In_Interval) { m_SpawnInterval = In_Interval; }
private:

	RandomModule* m_Random;
	Float2 m_SpawnRangeY;
	float m_SpawnInterval;
	float m_SpawnTimer;
	int m_SpawnIndex;
	bool m_IsSpawnEnable;
};
