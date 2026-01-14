// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ オブジェクトシェイク ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/15
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "Component.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// オブジェクトシェイク [◆]
// ======================================================================================================================================================
class ObjectShake : public Component
{
	// 定数
	inline static constexpr float DEFAULT_INTENSITY = 10.f;

public:

	/**
	* @brief 揺れ方
	*/
	enum class Type
	{
		Random = 0,			// 疑似乱数
		Perlin				// パーリンノイズ
	};

private:

	Type m_ShakeType;		// シェイクタイプ

	float m_CurrentTime;	// 現在時間
	float m_Duration;		// 継続時間

	Float2 m_Intensity;		// 強さ
	Float2 m_ShakeValue;	// 振れ幅
	PerlinNoiseF m_Noise;	// パーリンノイズ

	bool m_IsPlaying;		// 再生中かどうか

public:

	ObjectShake();

	void Awake() override;
	void Update() override;
	void Exit() override;

	String Name() const override { return U"Object Shake"; }

	/**
	* @brief シェイクの再生
	* @param itensity - 強さ
	* @param duration - 継続時間
	* @param type - 揺れ方
	*/
	void Play(float intensity = DEFAULT_INTENSITY, float duration = 1.f, Type type = Type::Random);
	void Play(Float2 intensity = Float2::One() * DEFAULT_INTENSITY, float duration = 1.f, Type type = Type::Random);
	void Stop();

	/**
	* @brief シェイクの振れ幅を取得
	* @return シェイクの振れ幅
	*/
	inline Float2 GetShakeValue() const { return m_ShakeValue; }
};
