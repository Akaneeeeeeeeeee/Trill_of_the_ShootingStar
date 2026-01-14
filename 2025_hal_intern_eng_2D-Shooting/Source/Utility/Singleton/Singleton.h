/*+===================================================================
	File: Singleton.h
	Summary: シングルトン
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/
#pragma once
#include "SingletonController.h"

template <typename T>
class Singleton
{
public:
	static T& GetInstance()
	{
		if (m_Instance == nullptr)
			std::call_once(m_OnceFlag, CreateInstance);

		return *m_Instance;
	}

protected:

	Singleton() = default;
	virtual ~Singleton() = default;

	// コピー・代入禁止
	Singleton(const Singleton&) = delete;
	Singleton& operator=(const Singleton&) = delete;

	static void CreateInstance()
	{
		m_Instance = new T();
		SingletonController::AddController(&Singleton<T>::Destroy);
	}

	static void Destroy()
	{
		delete m_Instance;
		m_Instance = nullptr;
	}

protected:

	static T* m_Instance;
	static std::once_flag m_OnceFlag;
};

template <typename T> std::once_flag Singleton<T>::m_OnceFlag;
template <typename T> T* Singleton<T>::m_Instance = nullptr;
