/*+===================================================================
	File: SingletonController.cpp
	Summary: シングルトンを管理するクラス
	Author: 青木雄一郎
	Date: 2025/10/02
===================================================================+*/
#include "SingletonController.h"

namespace
{
	int Count = 0;
	std::mutex Mutex;
	std::vector<SingletonController::Func> Controllers;
}

void SingletonController::AddController(_In_ Func In_Func)
{
	std::lock_guard<std::mutex> Lock(Mutex);
	if (Count < Controllers.max_size())
	{
		Controllers.push_back(In_Func);
		++Count;
	}
}

void SingletonController::ReleaseAll()
{
	std::lock_guard<std::mutex> Lock(Mutex);

	for (auto itr = Controllers.rbegin(); itr != Controllers.rend(); ++itr)
		(*itr)();
	Controllers.clear();
}
