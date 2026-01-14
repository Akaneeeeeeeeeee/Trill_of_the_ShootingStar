#include "GameObject.h"



GameObject::GameObject(const String& name,
	const Vector3D<float>& position, const Vector3D<float>& rotation, const Vector3D<float>& scale,
	bool isActive)
	: m_Name(name)
	, m_IsActive(isActive)
	, m_IsDestroy(false)
	, m_Transform(position, rotation, scale)
	, m_CallCBufferFunc(nullptr)
{
}


GameObject::~GameObject()
{
}

/*
* @brief	指定した名前のコンポーネントを削除
*/
void GameObject::RemoveComponent(const String& name)
{
	// コンポーネントが存在しない場合は何もしない
	if (m_Components.find(name) == m_Components.end()) { return; }
	m_Components[name]->Exit();
	m_Components.erase(name);
}

/*
* @brief	初期化
*/
void GameObject::Init(void)
{

}

/*
* @brief	更新
*/
void GameObject::Update(void)
{
	for (auto& component : m_Components)
	{
		// アクティブなコンポーネントのみ更新
		if(component.second->IsActive())
		{
			// 初回更新時にStartを呼び出す
			if (!component.second->IsInitialized())
			{
				component.second->Start();
				component.second->SetInitialized();
			}
			component.second->Update();
		}
	}
}

/*
* @brief	更新(後)
*/
void GameObject::LateUpdate(void)
{
	for (auto& component : m_Components)
	{
		if (component.second->IsActive())
		{
			component.second->LateUpdate();
		}
	}
}

/*
* @brief	描画
*/
void GameObject::Draw(void) const
{
	/*for (auto& component : m_Components)
	{
		component.second->Draw();
	}*/
}

/*
* @brief	終了
*/
void GameObject::Uninit(void)
{
	for (auto& component : m_Components)
	{
		component.second->Exit();
	}
	m_Components.clear();
}

void GameObject::OnDrawGizmos() const
{
	for (auto& component : m_Components)
	{
		component.second->OnDrawGizmos();
	}
}

void GameObject::SendScopedCBuffer() const
{
	if (m_CallCBufferFunc != nullptr)
	{
		m_CallCBufferFunc();
	}
}





// ======================================================================================================================================================
// オブジェクトシェイクの取得 [◆]
// ======================================================================================================================================================
ObjectShake* GameObject::GetObjectShake() noexcept
{
	if (!m_SelfShaker)
		m_SelfShaker = AddComponent<ObjectShake>(U"Object Shaker");

	return m_SelfShaker;
}





// ======================================================================================================================================================
// オブジェクトシェイクの再生 [◆]
// ======================================================================================================================================================
void GameObject::PlayShake(float intensity, float duration, ObjectShake::Type type)
{
	PlayShake(Float2(intensity, intensity), duration, type);
}

void GameObject::PlayShake(Float2 intensity, float duration, ObjectShake::Type type)
{
	GetObjectShake()->Play(intensity, duration, type);
}
