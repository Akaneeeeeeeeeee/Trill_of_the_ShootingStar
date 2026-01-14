#pragma once
#include "GameObject.h"
#include "EnemyBase.h"

/*
* @brief	Obstacle クラス
* @details	障害物クラス
* @author	赤根　和樹
* @date		2025-10-22
*/
class Obstacle : public GameObject
{
public:
	Obstacle(const String& name,
		const EnemyBase::MoveType movetype = EnemyBase::MoveType::Linear,
		const float speed = DEFAULT_ENEMY_SPEED,
		const float damage = DEFAULT_ENEMY_ATK,
		const Vector3& position = Vector3::Zero(),
		const Vector3& rotation = Vector3::Zero(),
		const Vector3& scale = DEFAULT_ENEMY_SCALE,
		const Vector3& direction = Vector3::Zero());
	~Obstacle();

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void Uninit(void) override;			// 終了

	void OnTriggerEnter(ColliderComponent* other) override;

	float GetDamage(void) const { return m_Damage; }	// ダメージ量の取得

protected:
	EnemyBase::MoveType m_MoveType;
	Vector3 m_Direction;	// 移動方向
	float m_Speed;			// 移動速度
	float m_Damage;		// ダメージ量
};

