// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ コンポーネントの基底クラス ]
//
// 制作者: 庄司　一路
// 日付:  2025/10/02
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "Utility.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// コンポーネント [◆]
// ======================================================================================================================================================
class Component
{
protected:

	uint m_Layer = 0U;				// レイヤー
	class GameObject* m_GameObject;	// ゲームオブジェクト

	bool m_CanRendering;				// 描画可能かどうか
	bool m_IsActive;					// アクティブかどうか
	bool m_IsInitialized;				// 初期化されているかどうか

public:



	Component(uint layer = 0U);
	virtual ~Component() = default;

	virtual void Awake() {}			// 初期化処理
	virtual void Start() {}			// 開始処理
	virtual void Update() {}		// 更新処理
	virtual void LateUpdate() {}	// 後更新処理
	virtual void Exit() {}			// 終了処理

	virtual void OnDrawGizmos() const {}	// ギズモ描画処理

	virtual String Name() const = 0;	// 名前の取得



	/**
	 * @brief アタッチされているゲームオブジェクトの取得
	 * @return アタッチされているゲームオブジェクトの参照
	 */
	GameObject* GetGameObject() const { return m_GameObject; }



	/**
	 * @brief コンポーネントレイヤーの取得
	 * @return コンポーネントのレイヤー
	 */
	const uint& GetLayer() const { return m_Layer; }



	/**
	 * @brief コンポーネントがアクティブかどうか
	 * @return アクティブかどうか
	 */
	const bool& IsActive() const { return m_IsActive; }



	/**
	* @brief コンポーネントが描画可能かどうか
	* @return 描画可能かどうか
	*/
	const bool& CanRendering() const { return m_CanRendering; }





	/**
	 * @brief コンポーネントのレイヤーを変更する
	 * @param layer - 変更後のレイヤー
	 */
	void ChangeLayer(uint layer) { m_Layer = layer; }



	/**
	 * @brief コンポーネントをアタッチするゲームオブジェクトの設定
	 * @param obj - アタッチされるゲームオブジェクト
	 */
	void SetGameObject(GameObject& obj) { m_GameObject = &obj; }



	/**
	 * @brief コンポーネントをアクティブ/非アクティブにする
	 * @param isActive - アクティブかどうか
	 */
	void SetActive(const bool isActive) { this->m_IsActive = isActive; }



	/*
	* @brief コンポーネントが初期化されているかどうか
	* @return 初期化されているかどうか
	*/
	bool IsInitialized() const { return this->m_IsInitialized; }



	/**
	* @brief コンポーネントの初期化状態を設定
	*/
	void SetInitialized() { this->m_IsInitialized = true; }
};
