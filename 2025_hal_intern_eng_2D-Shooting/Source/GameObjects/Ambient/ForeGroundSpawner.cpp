/*+===================================================================
	File: ForeGroundSpawner.cpp
	Summary: 前景オブジェクトを出現させるスポナーオブジェクト
	Author: 青木雄一郎
	Date: 2025/10/16
===================================================================+*/

// ===========================
//  include
// ===========================
#include "ForeGroundSpawner.h"
#include "SceneController.h"
#include "Times.h"

// ===========================
//  定数
// ===========================
namespace
{
	const FilePath c_TexturePathes[] = {
		U"Ambient/ForeObject/cloud.png",
		U"Ambient/ForeObject/cloud1.png",
	};
}

ForeGroundSpawner::ForeGroundSpawner(const String& In_Name, const Vector3D<float>& In_Position, const Vector3D<float>& In_Rotation, const Vector3D<float>& In_Scale, bool In_IsActive)
	: GameObject(In_Name, In_Position, In_Rotation, In_Scale, In_IsActive)
	, m_SpawnInterval(10.0f), m_SpawnRangeY{ -HEIGHT_HALF - HEIGHT_HALF, HEIGHT_HALF + HEIGHT_HALF }
	, m_SpawnTimer(0.0f), m_IsSpawnEnable(true), m_SpawnIndex(0)
{
	m_Random = new RandomModule();
}

ForeGroundSpawner::~ForeGroundSpawner()
{
	delete m_Random;
	m_Random = nullptr;
}

void ForeGroundSpawner::Update()
{
	if (!m_IsSpawnEnable)
		return;

	m_SpawnTimer += static_cast<float>(Times::DeltaTime());

	if (m_SpawnTimer >= m_SpawnInterval)
	{
		auto Scene = SceneController::GetInstance().GetCurrentScene();

		float SpawnPointY = m_Random->GetRandomFloat(m_SpawnRangeY.x, m_SpawnRangeY.y, 2);
		float MoveSpeed = Random<float>(150.0f, 200.f);

		auto Obj = Scene->CreateGameObject<ForeGroundObject>(
			U"ForeGroundObject" + ToString(m_SpawnIndex),
			c_TexturePathes[Random<uint>(0U, 1U)],
			MoveSpeed,
			MoveType_FG::Default);

		Obj->SetPosition({ GetPosition2D().x, SpawnPointY,0.0f });

		++m_SpawnIndex;
		m_SpawnTimer = 0.0f;
	}
}
