/*+===================================================================
	File: RandomModule.cpp
	Summary: ランダムモジュール
	Author: 青木雄一郎
	Date: 2025/10/16
===================================================================+*/

// ===========================
//  include
// ===========================
#include "RandomModule.h"

RandomModule::RandomModule()
{
	m_RandomDevice = new std::random_device();
	m_RandomMt = new std::mt19937((*m_RandomDevice)());
	m_RealDistribution = new std::uniform_real_distribution<float>(0.0f, RAND_MAX);
}

RandomModule::~RandomModule()
{
	delete m_RandomDevice;
	delete m_RandomMt;
	delete m_RealDistribution;
	m_RandomDevice = nullptr;
	m_RandomMt = nullptr;
	m_RealDistribution = nullptr;
}

int RandomModule::GetRandomInt(_In_ int In_Min, _In_ int In_Max)
{
	++In_Max;
	In_Max -= In_Min;

	return static_cast<int>((*m_RealDistribution)(*m_RandomMt)) % In_Max + In_Min;
}

float RandomModule::GetRandomFloat(_In_ float In_Min, _In_ float In_Max, _In_ int In_PointPos)
{
	float Result = 0.0f;
	int SetPointPos;
	int MaxVal;
	int MinVal;
	auto param = m_RealDistribution->param(); // 現在の乱数の最大値を保存

	// 少数の桁数を指定
	SetPointPos = static_cast<int>(pow(10, In_PointPos));

	// 最大値、最小値の桁を増やす
	MaxVal = static_cast<int>(In_Max * SetPointPos);
	MinVal = static_cast<int>(In_Min * SetPointPos);

	// 最大値を+1したところから、最小値を引く
	++MaxVal;
	MaxVal -= MinVal;

	if (MaxVal > RAND_MAX)
	{
		std::uniform_real_distribution<float>::param_type SetParam(0, static_cast<float>(MaxVal));
		m_RealDistribution->param(SetParam);
	}

	// 乱数の範囲を調節
	Result = static_cast<float>(static_cast<int>((*m_RealDistribution)(*m_RandomMt)) % MaxVal + MinVal);
	// 小数点位置を調節
	Result /= SetPointPos;

	// 乱数の範囲を元に戻す
	m_RealDistribution->param(param);

	return Result;
}
