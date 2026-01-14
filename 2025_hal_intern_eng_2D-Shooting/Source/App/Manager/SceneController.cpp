/*+===================================================================
	File: SceneController.cpp
	Summary: シーンを管理するクラス
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/

// ===========================
//  include
// ===========================
#include "SceneController.h"
#include "DrawRenderer.h"
#include "ColliderManager.h"

void SceneController::Update()
{
	m_HitStop->Update();	// ヒットストップの更新
	m_Flash->Update();		// フラッシュの更新

	// シーンの更新
	if (m_CurrentScene)
	{
		m_CurrentScene->ExecuteUpdate();
		ColliderManager::GetInstance().CheckAllCollisions();
		m_CurrentScene->ExecuteLateUpdate();
	}
}

void SceneController::Draw() const
{
	if (m_CurrentScene)
		m_CurrentScene->ExecuteDraw();

	m_Flash->Draw();
}

void SceneController::ExecChangeScene()
{
	if (m_NextScene)
	{
		if (m_CurrentScene)
		{
			DrawRenderer::GetInstance().RemoveAll();
			m_CurrentScene->Uninit();
			delete m_CurrentScene;
			m_CurrentScene = nullptr;
		}
		m_CurrentScene = m_NextScene;
		m_NextScene = nullptr;
		m_CurrentScene->ExecuteInitialize();
	}
}

void SceneController::DrawGizmos() const
{
	if (m_CurrentScene)
		m_CurrentScene->OnDrawGizmos();
}

void SceneController::ExecGetAsyncCreateTasks()
{
	if (m_CurrentScene)
		m_CurrentScene->GetAsyncCreateTasks();
}

void SceneController::ExecDestroyObjects()
{
	if (m_CurrentScene)
		m_CurrentScene->ExecuteDestroy();
}

void SceneController::Uninit()
{
	if (m_CurrentScene)
	{
		m_CurrentScene->Uninit();
		delete m_CurrentScene;
		m_CurrentScene = nullptr;
	}
	if (m_NextScene)
	{
		m_NextScene->Uninit();
		delete m_NextScene;
		m_NextScene = nullptr;
	}
}

SceneBase* SceneController::GetCurrentScene() const
{
	return m_CurrentScene;
}

SceneController::SceneController()
	: m_CurrentScene(nullptr)
	, m_NextScene(nullptr)
	, m_HitStop(std::make_unique<HitStop>())
	, m_Flash(std::make_unique<Flash>())
{
}

SceneController::~SceneController()
{
	/*if(m_CurrentScene)
	{
		m_CurrentScene->Uninit();
		delete m_CurrentScene;
		m_CurrentScene = nullptr;
	}
	if (m_NextScene)
	{
		m_NextScene->Uninit();
		delete m_NextScene;
		m_NextScene = nullptr;
	}*/
}
