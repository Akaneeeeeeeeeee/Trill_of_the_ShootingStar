// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 上下限のある浮動小数 ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/03
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// 上限と下限のあるfloat [◆]
// ======================================================================================================================================================
class SliderFloat
{
	// 定数
	static constexpr float EPSILON = 0.001f;	// 最小値と最大値の最小の差

	float m_Value;		// 値
	float m_MinValue;	// 最小値
	float m_MaxValue;	// 最大値

public:

	/**
	* @brief コンストラクタ
	* @param value - 現在の値
	* @param max - 最大値
	* @param min - 最小値
	*/
	SliderFloat(float value, float max = 100.f, float min = 0.f);





	/**
	* @brief 現在値の取得
	* @return 現在値の参照
	*/
	inline float GetCurrent() const { return m_Value; }



	/**
	* @brief 最小値の取得
	* @return 最小値の参照
	*/
	inline float GetMin() const { return m_MinValue; }



	/**
	* @brief 最大値の取得
	* @return 最大値の参照
	*/
	inline float GetMax() const { return m_MaxValue; }



	/**
	* @brief 現在値が最大値の何%か取得
	* @return 百分率
	*/
	inline float GetRate() const { return (m_Value - m_MinValue) / (m_MaxValue - m_MinValue); }





	/**
	* @brief 現在値の設定
	* @param value - 設定する値
	*/
	void SetCurrent(float value);

	/**
	* @brief 現在値の加算
	* @param value - 加算する値
	*/
	void AddCurrent(float value);



	/**
	* @brief 最小値の設定
	* @param minValue - 設定する最小値
	*/
	void SetMin(float minValue);

	/**
	* @brief 最小値の加算
	* @param minValue - 加算する最小値
	*/
	void AddMin(float minValue);



	/**
	* @brief 最大値の設定
	* @param maxValue - 設定する最大値
	*/
	void SetMax(float maxValue);

	/**
	* @brief 最大値の加算
	* @param maxValue - 加算する最大値
	*/
	void AddMax(float maxValue);



	/**
	* @brief パーセントで現在値を変更
	* @param rate - 百分率（0 ~ 1）
	*/
	void SetRate(float rate);



	void operator=(float value);
	void operator+=(float value);
	void operator-=(float value);
	void operator*=(float value);
	void operator/=(float value);

	float operator+(float value);
	float operator-(float value);
	float operator*(float value);
	float operator/(float value);

	bool operator>(float value);
	bool operator<(float value);
	bool operator>=(float value);
	bool operator<=(float value);
};
