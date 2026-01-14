/*+===================================================================
	File: SingletonController.h
	Summary: シングルトンを管理するクラス
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include <vector>
#include <algorithm>
#include <mutex>
#include <functional>

class SingletonController
{
public:
	using Func = std::function<void()>;

	static void AddController(_In_ Func In_Func);

	static void ReleaseAll();
};
