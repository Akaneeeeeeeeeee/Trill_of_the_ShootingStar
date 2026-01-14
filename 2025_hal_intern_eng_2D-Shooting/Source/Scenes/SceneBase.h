/*+===================================================================
	File: SceneBase.h
	Summary: シーンの基底クラス
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include <Siv3D.hpp>
#include <Windows.h>
#include "GameObject.h"

class AsyncObj
{
public:
	AsyncObj() = default;
	~AsyncObj() = default;

	inline GameObject* Get()
	{
		if (!m_Obj)
		{
			if (m_Future.valid())
			{
				m_Obj = m_Future.get();
				m_Obj->Init();
				m_IsInitialized = true;
				return m_Obj;
			}
		}

		return m_Obj;
	}

	inline void SetFuture(_In_ std::future<GameObject*>&& In_Future)
	{
		m_Future = std::move(In_Future);
	}

	inline bool IsInitialized() const noexcept { return m_IsInitialized; }

private:
	GameObject* m_Obj = nullptr;
	std::future<GameObject*> m_Future;
	bool m_IsInitialized = false;
};

class SceneBase
{
	friend class SceneController;
public:
	SceneBase();
	virtual ~SceneBase();

	inline void SetBackColor(_In_ const ColorF& color) { m_BackColor = color; }

	inline ColorF GetBackColor() const { return m_BackColor; }

	template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	T* CreateGameObject();

	template<typename T, typename ...Args, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	T* CreateGameObject(_In_ Args... arg);

	template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	AsyncObj* CreateGameObjectAsync();

	template<typename T, typename ...Args, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	AsyncObj* CreateGameObjectAsync(_In_ Args... arg);

	template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	T* GetGameObject(_In_ const String& In_Name);

	template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	T* FindGameObjectOfContainsName(_In_ const String& In_PartName);

	template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	std::vector<T*> FindGameObjectsOfContainsName(_In_ const String& In_PartName);

	template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type* = nullptr>
	int CountGameObjectsOfType(_In_ bool In_IsIncludeInvalid = false);

protected:
	// 継承先で使用するもの
	virtual void Init() = 0;
	virtual void Uninit() = 0;
	virtual void Update() = 0;
	virtual void LateUpdate() = 0;
	virtual void Draw() const = 0;

private:
	/// @brief 初期化処理を実行します。
	void ExecuteInitialize();
	/// @brief 更新処理を実行します。
	void ExecuteUpdate();
	/// @brief 遅延更新処理を実行します。
	void ExecuteLateUpdate();
	/// @brief 描画処理を実行します。
	void ExecuteDraw() const;
	/// @brief 破棄処理を実行します。
	void ExecuteDestroy();
	/// @brief ギズモを描画するための関数です。
	void OnDrawGizmos() const;
	/// @brief 非同期で作成中のゲームオブジェクトのタスクが完了するまで待機します。
	void GetAsyncCreateTasks() noexcept;

	/// @brief ゲームオブジェクトの追加
	void AddGameObject(_In_ GameObject* In_Obj);

	void AddGameObjectFromAsync(_In_ GameObject* In_Obj, _In_ bool In_ExecInit);

private:
	std::unordered_map<String, GameObject*> m_mapObjects; // シーン内のゲームオブジェクトを管理するマップ
	std::vector<String> m_vecItems; // ゲームオブジェクトの名前を管理するベクター
	ColorF m_BackColor = ColorF(0.0, 0.0, 0.0, 1.0); // シーンの背景色
	std::list<AsyncObj*> m_listAsyncCreateTasks; // 非同期で作成中のゲームオブジェクトのタスク一覧
};

/// @brief SceneBase に新しい GameObject 派生オブジェクトを追加します。
/// @tparam T GameObject を継承した型。
/// @return 追加されたオブジェクトへのポインタ。既に同名のオブジェクトが存在する場合は nullptr を返します。
template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline T* SceneBase::CreateGameObject()
{
	// T のインスタンスを作成
	T* obj = new T();

	for (auto& itr : m_vecItems)
	{
		if (itr == obj->GetName())
		{
			// 既に存在する場合は追加しない
			delete obj;
			return nullptr;
		}
	}
	// 名前をベクターに追加し、マップにオブジェクトを登録
	AddGameObject(obj);
	return obj;
}

/// @brief ゲームオブジェクトの追加
/// @tparam T GameObject を継承した型。
/// @tparam ...args コンストラクタの引数の型
/// @param ...arg コンストラクタの引数
/// @return 追加したゲームオブジェクトのポインタ、追加に失敗した場合はnullptr
template<typename T, typename ...Args, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline T* SceneBase::CreateGameObject(Args ...arg)
{
	// T のインスタンスを作成
	T* obj = new T(arg...);

	for (auto& itr : m_vecItems)
	{
		if (itr == obj->GetName())
		{
			// 既に存在する場合は追加しない
			delete obj;
			return nullptr;
		}
	}
	// 名前をベクターに追加し、マップにオブジェクトを登録
	AddGameObject(obj);
	return obj;
}

/// @brief 非同期でゲームオブジェクトを作成します。
/// @tparam T GameObjectを継承した型。
/// @param In_Name 作成するゲームオブジェクトの名前。
/// @param In_Callback 作成完了時に呼び出されるコールバック関数。
template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline AsyncObj* SceneBase::CreateGameObjectAsync()
{
	auto Future = std::async(std::launch::async, [this]() {
		T* obj = new T();
		return static_cast<GameObject*>(obj);
		}
	);
	AsyncObj* Obj = new AsyncObj();
	Obj->SetFuture(std::move(Future));
	m_listAsyncCreateTasks.push_back(Obj);
	return Obj;
}

template<typename T, typename ...Args, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline AsyncObj* SceneBase::CreateGameObjectAsync(_In_ Args ...arg)
{
	// 引数をまとめてラムダにムーブで渡す
	auto ArgsTuple = std::make_tuple(std::forward<Args>(arg)...);

	// std::async の結果を一旦 fut に受けてからコンテナに move する
	auto fut = std::async(std::launch::async,
		[this, ArgsTuple = std::move(ArgsTuple)]() mutable -> GameObject*
		{
			// tuple を展開して T を構築
			T* obj = std::apply(
				[](auto&&... unpack) { return new T(std::forward<decltype(unpack)>(unpack)...); },
				std::move(ArgsTuple)
			);

			// future の型を std::future<GameObject*> に合わせるため GameObject* を返す
			return static_cast<GameObject*>(obj);
		});

	AsyncObj* Obj = new AsyncObj();
	Obj->SetFuture(std::move(fut));
	m_listAsyncCreateTasks.push_back(Obj);
	return Obj;
}

template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline T* SceneBase::GetGameObject(const String& In_Name)
{
	auto itr = m_mapObjects.find(In_Name);

	if (itr == m_mapObjects.end())
		return nullptr;

	return static_cast<T*>(itr->second);
}

/// @brief 指定した名前を含むゲームオブジェクトを検索し、初めに見つかったものへのポインタを返します。
/// @brief 型Tにキャスト可能なオブジェクトのみを対象とします。
/// @brief destroyフラグが立っているオブジェクトは無視します。
/// @tparam T GameObjectを継承した型。
/// @param In_PartName 検索する部分名を表す文字列。
/// @return 部分名が一致するゲームオブジェクトが見つかった場合はそのポインタ、見つからない場合はnullptrを返します。
template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline T* SceneBase::FindGameObjectOfContainsName(const String& In_PartName)
{
	for (auto& itr : m_mapObjects)
	{
		if(itr.first.contains(In_PartName))
		{
			auto ptr = dynamic_cast<T*>(itr.second);

			if (ptr != nullptr && !ptr->GetIsDestroy())
				return ptr;
		}
	}
	return nullptr;
}

/// @brief 指定した名前を含むゲームオブジェクトをすべて検索し、そのポインタのVectorを返します。
/// @brief 型Tにキャスト可能なオブジェクトのみを対象とします。
/// @brief destroyフラグが立っているオブジェクトは無視します。
/// @tparam T GameObjectを継承した型。
/// @param In_PartName 検索する部分名を表す文字列。
/// @return 部分名が一致するゲームオブジェクトのポインタのVector。
template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline std::vector<T*> SceneBase::FindGameObjectsOfContainsName(const String& In_PartName)
{
	std::vector<T*> Result;

	for (auto& itr : m_mapObjects)
	{
		if (itr.first.contains(In_PartName))
		{
			auto ptr = dynamic_cast<T*>(itr.second);

			if (ptr != nullptr && !ptr->GetIsDestroy())
				Result.push_back(ptr);
		}
	}
	// RVOを期待
	return Result;
}

template<typename T, typename std::enable_if<std::is_base_of<GameObject, T>::value>::type*>
inline int SceneBase::CountGameObjectsOfType(bool In_IsIncludeInvalid)
{
	int Count = 0;
	for (auto& itr : m_mapObjects)
	{
		auto ptr = dynamic_cast<T*>(itr.second);
		if (ptr != nullptr)
		{
			if (In_IsIncludeInvalid)
				++Count;
			else if (static_cast<GameObject*>(ptr)->GetIsActive())
				++Count;
		}
	}

	return Count;
}
