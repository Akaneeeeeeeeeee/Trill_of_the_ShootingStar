#pragma once
#include "GameObject.h"

namespace {
	static constexpr float DEFAULT_BULLET_LIFETIME = 5.0f;			// デフォルトの弾の寿命
}

class CircleCollider; // 円形当たり判定コンポーネントの前方宣言

/*
* @brief	Bullet クラス
* @details	弾のクラス
* @author	赤根　和樹
* @date		2025-10-06
*/
class Bullet : public GameObject
{
	friend class BulletPoolObj;
public:
	enum BulletTag
	{
		BulletTag_Player,	// プレイヤーの弾
		BulletTag_Enemy,	// 敵の弾
	};


	Bullet(const String& name,
		const Vector3D<float>& direction,
		const float damage,
		const float bulletspeed,
		const Vector3D<float>& position = Vector3D<float>::Zero(),
		const Vector3D<float>& rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& scale = Vector3D<float>::One(),
		const float lifetime = DEFAULT_BULLET_LIFETIME,
		const bool IsActive = true);
	~Bullet();

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override;		// 更新(後)
	void Draw(void) const override;		// 描画
	void Uninit(void) override;			// 終了

	// 当たり判定系
	void OnTriggerEnter(ColliderComponent* other) override;
	void OnTriggerStay(ColliderComponent* other) override;
	void OnTriggerExit(ColliderComponent* other) override;

	void Move(void);	// 移動

	// アクセサー
	Vector3D<float> GetDirection(void) const { return m_Direction; }	// 進行方向の取得
	float GetDamage(void) const { return m_Damage; }					// ダメージ量の取得
	float GetLifeTime(void) const { return m_LifeTime; }				// 寿命の取得
	float GetSpeed(void) const { return m_Speed; }						// 速度の取得
	void SetColor(const ColorF& color);									// 色の設定

	inline BulletTag GetBulletTag() const { return m_BulletTag; }			// 弾のタグの取得
	void InitBulletTag(const BulletTag tag);	// 弾のタグの設定

	inline void SetDirection(const Vector3D<float>& direction) { m_Direction = direction; }	// 進行方向の設定
	inline void SetDamage(const float damage) { m_Damage = damage; }					// ダメージ量の設定
	inline void SetLifeTime(const float lifetime) { m_LifeTime = lifetime; }				// 寿命の設定
	inline void SetSpeed(const float speed) { m_Speed = speed; }						// 速度の設定

protected:
	Vector3 m_Direction;	// 弾の進行方向
	float m_Damage;			// 弾のダメージ量
	float m_Speed;			// 弾の速度
	float m_LifeTime;		// 弾の寿命
	BulletTag m_BulletTag; // 弾のタグ

	CircleCollider* m_CircleCollider; // 円形当たり判定コンポーネント
};

