#pragma once
#include "Transform.h"
#include "Component.h"
#include "ObjectShake.h"

class ColliderComponent;

/**
* @brief  GameObject クラス
* @details コンポーネントの取り外し、管理、更新を行う
* @author  赤根　和樹
* @date    2025-10-02
*/
class GameObject
{
public:
	// コンストラクタ
	GameObject() = delete;
	GameObject(const String& name,
		const Vector3D<float>& position = Vector3D<float>::Zero(),
		const Vector3D<float>& rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& scale = Vector3D<float>::One(),
		bool isActive = true);

	// デストラクタ
	virtual ~GameObject();

	// コンポーネントの追加
	template<typename T>
	T* AddComponent(const String& name)
	{
		// 継承チェック
		static_assert(std::is_base_of<Component, T>::value, "");
		// 同じ名前のコンポーネントが存在する場合は追加しない
		if (m_Components.find(name) != m_Components.end()) { return nullptr; }

		// コンポーネントを追加
		m_Components[name] = this->CreateComponent<T>();
		// オーナーオブジェクトを設定
		m_Components[name]->SetGameObject(*this);
		m_Components[name]->Awake();
		// コンポーネントを返す
		return static_cast<T*>(m_Components[name].get());
	}
	// 可変長引数対応版
	template<typename T, typename ...Args>
	T* AddComponent(const String& name, Args... args)
	{
		// 継承チェック
		static_assert(std::is_base_of<Component, T>::value, "");
		// 同じ名前のコンポーネントが存在する場合は追加しない
		if (m_Components.find(name) != m_Components.end())
		{
			return nullptr;
		}

		// コンポーネントを追加
		m_Components[name] = this->CreateComponent<T>(args...);
		// オーナーオブジェクトを設定
		m_Components[name]->SetGameObject(*this);
		m_Components[name]->Awake();
		// コンポーネントを返す
		return static_cast<T*>(m_Components[name].get());
	}


	// 指定した名前のコンポーネントを取得
	template<typename T>
	T* GetComponent(const String& name)
	{
		// コンポーネントが存在しない場合はnullptrを返す
		if (m_Components.find(name) == m_Components.end()) { return nullptr; }
		// コンポーネントを返す
		return static_cast<T*>(m_Components[name].get());
	}

	// 指定した名前のコンポーネントを削除
	void RemoveComponent(const String& name);

	virtual void Init(void);			// 初期化
	virtual void Update(void);			// 更新
	virtual void LateUpdate(void);		// 更新(後)
	virtual void Draw(void) const;		// 描画
	virtual void Uninit(void);			// 終了

	virtual void OnDrawGizmos() const; // ギズモ描画
	virtual void SendScopedCBuffer() const;	// GPUに定数バッファを送信

	// 当たり判定系
	virtual void OnTriggerEnter([[maybe_unused]] ColliderComponent* other) {};
	virtual void OnTriggerStay([[maybe_unused]] ColliderComponent* other) {};
	virtual void OnTriggerExit([[maybe_unused]] ColliderComponent* other) {};

	virtual const String& GetName(void) const { return m_Name; }	// 名前の取得
	virtual bool GetIsActive(void) { return m_IsActive; }			// アクティブ状態の取得

	virtual bool GetIsDestroy(void) { return m_IsDestroy; }			// 破棄状態の取得
	virtual void Destroy(void) { m_IsDestroy = true; }				// 破棄フラグの設定


	virtual const Transform& GetTransform(void) const { return m_Transform; }					// トランスフォームの取得
	virtual Transform* GetTransformPtr(void) { return &m_Transform; }							// トランスフォームのポインタ取得
	virtual Vector3D<float> GetPosition(void) const { return m_Transform.GetPosition(); }		// 位置の取得
	virtual Vector2D<float> GetPosition2D(void) const { return m_Transform.GetPosition2D(); }	// 2D位置の取得
	virtual Vector3D<float> GetRotation(void) const { return m_Transform.GetRotation(); }		// 回転の取得
	virtual float GetRotationZ(void) const { return m_Transform.GetRotationZ(); }				// Z回転の取得
	virtual Vector3D<float> GetScale(void) const { return m_Transform.GetScale(); }				// スケールの取得
	virtual float GetRadius(void) const { return m_Transform.GetRadius(); }						// 半径の取得(円形当たり判定用)
	virtual Mat4x4 GetWorldMatrix(void) const { return m_Transform.GetWorldMatrix(); }			// ワールド行列の取得

	virtual void SetPosition(const Vector3D<float>& position) { m_Transform.SetPosition(position); }		// 位置の設定
	virtual void SetRotation(const Vector3D<float>& rotation) { m_Transform.SetRotation(rotation); }		// 回転の設定
	virtual void SetScale(const Vector3D<float>& scale) { m_Transform.SetScale(scale); }					// スケールの設定

	/**
	* @brief オブジェクトシェイクの取得
	* @return オブジェクトシェイクのポインタ
	*/
	ObjectShake* GetObjectShake() noexcept;

	/**
	* @brief オブジェクトシェイクの揺れ幅を取得
	* @return オブジェクトシェイクの揺れ幅
	*/
	inline Float2 GetShakeValue() noexcept { return GetObjectShake()->GetShakeValue(); }



	/**
	* @brief オブジェクトシェイクの再生
	* @param itensity - 強さ
	* @param duration - 継続時間
	* @param type - 揺れ方
	*/
	void PlayShake(float intensity, float duration = 1.f, ObjectShake::Type type = ObjectShake::Type::Random);
	void PlayShake(Float2 intensity, float duration = 1.f, ObjectShake::Type type = ObjectShake::Type::Random);



	/**
	* @brief オブジェクトシェイクの設定
	* @param os - オブジェクトシェイクのコンポーネント
	*/
	inline void SetObjectShake(ObjectShake* os) { if (!m_SelfShaker) m_SelfShaker = os; }

	void SetCallCBufferFunc(const std::function<void()>& func) { m_CallCBufferFunc = func; }

private:
	// コンポーネントの生成
	template<typename T, typename ...Args>
	std::unique_ptr<T> CreateComponent(Args... arg)
	{
		// 継承チェック
		static_assert(std::is_base_of<Component, T>::value, "TはComponentを継承していません");
		// コンポーネントの生成
		std::unique_ptr<T> component = std::make_unique<T>(arg...);
		return std::move(component);
	}

	class ObjectShake* m_SelfShaker = nullptr;	// オブジェクトシェイク

protected:
	String m_Name;					// 名前
	Transform m_Transform;			// トランスフォーム
	bool m_IsActive;				// アクティブ状態
	bool m_IsDestroy;				// 破棄状態
	std::unordered_map<String, std::unique_ptr<Component>> m_Components;	// コンポーネントの管理

	std::function<void()> m_CallCBufferFunc;
};
