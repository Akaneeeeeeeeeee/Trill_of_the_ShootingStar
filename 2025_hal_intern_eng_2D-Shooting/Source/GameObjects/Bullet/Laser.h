#pragma once
#include "Bullet/Bullet.h"

class RectComponent;
class CircleCollider;

/*
* @brief	Laser クラス
* @details	レーザー弾のクラス
* @author	赤根　和樹
* @date		2025-10-21
*/
class Laser : public Bullet
{
public:
	Laser(const String& name,
		const Vector3& direction,
		const float damage,
		const float speed,
		const Vector3& position = Vector3::Zero(),
		const float length = 80.0f,
		const float lifetime = DEFAULT_BULLET_LIFETIME,
		const ColorF& color = Palette::Aqua);
	~Laser();

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override;		// 更新(後)
	void Draw(void) const override;		// 描画
	void Uninit(void) override;			// 終了

private:
	float m_Length;        // ビームの長さ
	float m_ElapsedTime;   // 経過時間
	ColorF m_BeamColor;    // ビームの色

	RectComponent* m_Rect;  // ビームの見た目（矩形）
	std::vector<Bullet*> m_Bullets;  // 円形コライダー
};
