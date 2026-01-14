// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ フラッシュ ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/17
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "Volume.h"
#include "Easing.h"
#include "Textures.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// フラッシュ [◆]
// ======================================================================================================================================================
class Flash
{
	// 定数
	static constexpr float SPRITE_MAX_ALPHA = 0.5f;						// スプライトの最大アルファ
	static constexpr float SAMPLING_SCALE_BEGIN = 10.f;					// 再生時のブルームのサンプリング距離
	static constexpr float SAMPLING_SCALE_END = 1.f;					// 終了時のブルームのサンプリング距離
	static constexpr float THRESHOLD_BEGIN = 0.1f;						// 再生時のブルームのしきい値
	static constexpr float THRESHOLD_END = BLOOM_DEFAULT_THRESHOLD;		// 終了時のブルームのしきい値
	static constexpr float INTENSITY_BEGIN = 3.f;						// 再生時のブルームの強さ
	static constexpr float INTENSITY_END = BLOOM_DEFAULT_INTENSITY;		// 終了時のブルームの強さ

	float m_CurrentTime;
	float m_Duration;
	Ease::Setting m_Ease;
	RectF m_Rect;
	TextureKey m_Texture;

	bool m_IsPlaying;

public:

	Flash();

	void Update();
	void Draw() const;

	/**
	* @brief ヒットストップの再生
	* @param duration - 継続時間
	* @param ease - イージング
	*/
	void Play(float duration, TextureKey texture = TextureKey::Empty(), Ease::Setting ease = Ease::Setting(Ease::IO::In, Ease::Type::Circle));
	void Stop();
};
