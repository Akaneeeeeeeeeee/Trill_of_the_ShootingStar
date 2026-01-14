#pragma once
#include "GameObject.h"
#include "DrawRenderer.h"

class RectComponent;

namespace {
	inline constexpr float DEFAULT_EFFECT_LIFETIME = 3.0f;	// デフォルトのエフェクト寿命(秒)
	inline constexpr Point DEFAULT_UV_SPLIT = Point{ 1,1 }; // デフォルトのUV分割数
	inline constexpr Float3 DEFAULT_EFFECT_SCALE = Float3(150.f, 150.f, 1.f);	// デフォルトのエフェクトの大きさ

}

/*
* @brief	EffectBase クラス
* @details	エフェクトの基底クラス
* @remark	このクラスが実態を持つことはない
* @remark	RectComponentに張り付けたテクスチャをアニメーションさせる想定
* @auther	赤根　和樹
* @date		2025-10-20
*/
class EffectBase : public GameObject
{
public:
	EffectBase(const String& name,
		const float lifetime,
		const Point splitnum,
		const ColorF& color,
		const Vector3D<float>& position,
		const Vector3D<float>& rotation,
		const Vector3D<float>& scale,
		std::unique_ptr<CBuffer<Float4>> cbuffer);

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override = 0;		// 更新(後)
	void Draw(void) const override = 0;		// 描画
	void Uninit(void) override = 0;			// 終了

	inline void SetRoopNum(_In_ int In_RoopNum) noexcept { m_RoopNum = In_RoopNum; } // ループ回数設定

protected:
	virtual ~EffectBase() = default;

	RectComponent* m_RectComponent; // 描画用コンポーネント
	float m_LifeTime;				// エフェクトの寿命(効果が継続のものでなければ規定時間再生)
	float m_ElapsedTime;			// 経過時間
	float m_FrameSpeed;				// フレームの更新速度
	int m_RoopNum;					// ループ回数
	int m_RoopNumCounter;			// ループ回数カウンター
	ColorF m_Color;					// エフェクトの
	Point m_SplitNum;				// 分割数
	Vector2 m_UVpos;				// UV座標
	std::unique_ptr<CBuffer<Float4>> m_CBuffer;
};
