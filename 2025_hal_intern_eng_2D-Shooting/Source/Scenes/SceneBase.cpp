/*+===================================================================
	File: SceneBase.h
	Summary: シーンの基底クラス
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/
#include "SceneBase.h"
#include "CameraObject.h"

SceneBase::SceneBase()
{
	m_mapObjects.clear();
	m_vecItems.clear();
}

SceneBase::~SceneBase()
{
	// 保持しているオブジェクトをすべて破棄
	for (auto& itr : m_mapObjects)
	{
		itr.second->Uninit();
		delete itr.second;
		itr.second = nullptr;
}
	m_mapObjects.clear();
	m_vecItems.clear();
}

void SceneBase::ExecuteInitialize()
{
	// 背景色を設定
	//Scene::SetBackground(m_BackColor);

	// 継承先シーンの初期化
	CreateGameObject<CameraObject>();
	Init();
}

void SceneBase::ExecuteUpdate()
{
	// 保持しているゲームオブジェクトのアップデート
	for (auto& itr : m_mapObjects)
	{
		if(itr.second->GetIsActive())
			itr.second->Update();
	}

	// 継承先シーンのアップデート
	Update();
}

void SceneBase::ExecuteLateUpdate()
{
	// 保持しているゲームオブジェクトの遅延アップデート
	for (auto& itr : m_mapObjects)
	{
		if (itr.second->GetIsActive())
			itr.second->LateUpdate();
	}

	// 継承先シーンの遅延アップデート
	LateUpdate();
}

void SceneBase::ExecuteDraw() const
{
	// 保持しているゲームオブジェクトの描画
	for (auto& itr : m_mapObjects)
	{
		if (itr.second->GetIsActive())
			itr.second->Draw();
	}
	// 継承先シーンの描画
	Draw();
}

void SceneBase::ExecuteDestroy()
{
	// 保持しているオブジェクトの破棄予約に登録されているものを破棄
	for (auto itr = m_mapObjects.begin();itr != m_mapObjects.end();)
	{
		if ((*itr).second->GetIsDestroy())
		{
			m_vecItems.erase(std::remove(m_vecItems.begin(), m_vecItems.end(), (*itr).first), m_vecItems.end());
			(*itr).second->Uninit();
			delete (*itr).second;
			(*itr).second = nullptr;
			itr = m_mapObjects.erase(itr);
		}
		else
		{
			++itr;
		}
	}
}

void SceneBase::OnDrawGizmos() const
{
	// 保持しているゲームオブジェクトのギズモ描画
	for (auto& itr : m_mapObjects)
	{
		if (itr.second->GetIsActive())
			itr.second->OnDrawGizmos();
	}
}

void SceneBase::GetAsyncCreateTasks() noexcept
{
	// 非同期で作成中のゲームオブジェクトのタスクが完了するまで待機
	for (auto& task : m_listAsyncCreateTasks)
	{
		auto ptr = task->Get();
		bool ExecInit = !task->IsInitialized();
		if (ptr)
		{
			AddGameObjectFromAsync(ptr, ExecInit);
		}
	}
	// タスク一覧をクリア
	for (auto& task : m_listAsyncCreateTasks)
	{
		delete task;
		task = nullptr;
	}
	m_listAsyncCreateTasks.clear();
}

void SceneBase::AddGameObject(_In_ GameObject* In_Obj)
{
	// 追加する際に初期化も行う
	In_Obj->Init();

	// 名前をベクターに追加し、マップにオブジェクトを登録
	m_vecItems.push_back(In_Obj->GetName());
	m_mapObjects.insert({ In_Obj->GetName(), In_Obj });
}

void SceneBase::AddGameObjectFromAsync(_In_ GameObject* In_Obj, _In_ bool In_ExecInit)
{
	for (auto& itr : m_vecItems)
	{
		if (itr == In_Obj->GetName())
		{
			// 既に存在する場合は追加しない
			In_Obj->Uninit();
			delete In_Obj;
			return;
		}
	}

	// 初期化が必要な場合は初期化を行う
	if(In_ExecInit)
		In_Obj->Init();

	m_vecItems.push_back(In_Obj->GetName());
	m_mapObjects.insert({ In_Obj->GetName(), In_Obj });
}
