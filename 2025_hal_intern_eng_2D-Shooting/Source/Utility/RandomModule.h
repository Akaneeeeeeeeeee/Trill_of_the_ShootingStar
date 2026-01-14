/*+===================================================================
	File: RandomModule.h
	Summary: ランダムモジュール
	Author: 青木雄一郎
	Date: 2025/10/16
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include <random>


class RandomModule
{
public:
	RandomModule();
	~RandomModule();

	int GetRandomInt(_In_ int In_Min, _In_ int In_Max);

	/// @brief 指定された範囲と小数点位置でランダムな浮動小数点数を生成します。
	/// @param In_Min 生成される乱数の最小値。
	/// @param In_Max 生成される乱数の最大値。
	/// @param In_PointPos 小数点以下の桁数を指定します。
	/// @return 指定された範囲と小数点位置に従ったランダムな浮動小数点数。
	float GetRandomFloat(_In_ float In_Min, _In_ float In_Max, _In_ int In_PointPos);

private:
	std::random_device* m_RandomDevice; // 乱数生成器のシード
	std::mt19937* m_RandomMt; // メルセンヌ・ツイスタの乱数エンジン
	std::uniform_real_distribution<float>* m_RealDistribution; // 実数型の一様分布
};
