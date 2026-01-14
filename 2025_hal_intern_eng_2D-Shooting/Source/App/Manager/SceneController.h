/*+===================================================================
	File: SceneController.h
	Summary: シーンを管理するクラス
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "Singleton.h"
#include "SceneBase.h"
#include "HitStop.h"
#include "Flash.h"

class SceneController : public Singleton<SceneController>
{
	friend class Singleton<SceneController>;
public:

	template<typename T, typename std::enable_if<std::is_base_of<SceneBase, T>::value>::type* = nullptr>
	SceneBase* FirstLoad();

	/// @brief オブジェクトの状態を更新します。
	void Update();
	/// @brief オブジェクトの描画を行います。
	void Draw() const;
	/// @brief シーンの変更を実行します。
	void ExecChangeScene();
	/// @brief ギズモを描画します。
	void DrawGizmos() const;

	/// @brief 非同期で作成中のゲームオブジェクトのタスクが完了するまで待機します。
	void ExecGetAsyncCreateTasks();

	/// @brief 破棄予約されているオブジェクトを破棄します。
	void ExecDestroyObjects();

	void Uninit();

	/// @brief 現在のシーンを取得します。
	/// @return 現在アクティブな SceneBase オブジェクトへのポインタ。
	SceneBase* GetCurrentScene() const;

	template<typename T, typename std::enable_if<std::is_base_of<SceneBase, T>::value>::type* = nullptr>
	SceneBase* ChangeScene();

	/**
	* @brief ヒットストップの再生
	* @param duration - 継続時間
	* @param in - 止まるまでのイージング
	* @param out - 戻るまでのイージング
	*/
	inline void PlayHitStop(float duration, Ease::Setting in = Ease::Setting(Ease::IO::Out, Ease::Type::Circle), Ease::Setting out = Ease::Setting(Ease::IO::In, Ease::Type::Circle))
	{
		m_HitStop->Play(duration, in, out);
	}

	/**
	* @brief ヒットストップの停止
	*/
	inline void StopHitStop() { m_HitStop->Stop(); }

	/**
	* @brief フラッシュの再生
	* @param duration - 継続時間
	* @param ease - イージング
	*/
	inline void PlayFlash(float duration, TextureKey texture = TextureKey::Empty(), Ease::Setting ease = Ease::Setting(Ease::IO::Linear, Ease::Type::Linear))
	{
		m_Flash->Play(duration, texture, ease);
	}

	/**
	* @brief フラッシュの停止
	*/
	inline void StopFlash() { m_Flash->Stop(); }

private:
	SceneController();
	~SceneController();

private:
	SceneBase* m_CurrentScene;
	SceneBase* m_NextScene;

	std::unique_ptr<HitStop> m_HitStop;
	std::unique_ptr<Flash> m_Flash;
};

template<typename T, typename std::enable_if<std::is_base_of<SceneBase, T>::value>::type*>
inline SceneBase* SceneController::FirstLoad()
{
	// すでにシーンが存在する場合は何もしない
	if (m_CurrentScene != nullptr)
		return nullptr;

	// 新しいシーンを生成して初期化
	m_CurrentScene = new T();
	m_CurrentScene->ExecuteInitialize();

	return m_CurrentScene;
}

template<typename T, typename std::enable_if<std::is_base_of<SceneBase, T>::value>::type*>
inline SceneBase* SceneController::ChangeScene()
{
	if(m_NextScene != nullptr)
	{
		// すでに次のシーンが設定されている場合は何もしない
		return nullptr;
	}

	// 新しいシーンを生成
	m_NextScene = new T();

	return m_NextScene;
}
