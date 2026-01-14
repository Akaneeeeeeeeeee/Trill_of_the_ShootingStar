#pragma once
#include "EffectBase.h"

/*
* @brief	ExplosionEffect クラス
* @details	爆発エフェクト
* @author	赤根　和樹
* @date		2025-10-22
*/
class ExplosionEffect final : public EffectBase
{
public:
	ExplosionEffect(
		const String& name,
		const float lifetime,
		const Point splitnum = Point{ 1,1 },
		const ColorF& color = Palette::White,
		const Vector3D<float>& position = Vector3D<float>::Zero(),
		const Vector3D<float>& rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& scale = Vector3D<float>::One());

	~ExplosionEffect();

	void Init(void) override;
	void Update(void) override;
	void LateUpdate(void) override;
	void Draw(void) const override;
	void Uninit(void) override;
	void SendScopedCBuffer(void) const override;
};

