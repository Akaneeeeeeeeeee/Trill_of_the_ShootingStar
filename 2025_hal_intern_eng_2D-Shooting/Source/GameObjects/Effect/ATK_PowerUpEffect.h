#pragma once
#include "EffectBase.h"

/*
* @brief	ATK_PowerUpEffect クラス
* @details	攻撃力増加エフェクト
* @author	赤根　和樹
* @date		2025-10-22
*/
class ATK_PowerUpEffect final : public EffectBase
{
public:
	ATK_PowerUpEffect(
		Transform* parentTransform,
		const String& name,
		const float lifetime,
		const Point splitnum = Point{ 1,1 },
		const ColorF& color = Palette::White,
		const Vector3D<float>& PosOffset = Vector3D<float>::Zero(),
		const Vector3D<float>& rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& scale = Vector3D<float>::One());
	~ATK_PowerUpEffect();

	void Init(void) override;
	void Update(void) override;
	void LateUpdate(void) override;
	void Draw(void) const override;
	void Uninit(void) override;

	void SendScopedCBuffer(void) const override;

private:
	Vector3 m_PosOffset;
	Transform* m_ParentTransform;
};

