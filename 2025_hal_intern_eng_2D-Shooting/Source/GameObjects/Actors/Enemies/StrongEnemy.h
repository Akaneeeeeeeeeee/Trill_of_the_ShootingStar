#pragma once
#include "EnemyBase.h"
#include "Bullet/ShotPattern/CircleShot.h"

/*
* @brief	StrongEnemy クラス
* @details	強い敵キャラクター
* @author	赤根　和樹
* @date		2025-10-02
*/
class StrongEnemy final : public EnemyBase
{
public:
	StrongEnemy(const String& name,
		const int stagecount,
		const int phasecount,
		const MoveType movetype = MoveType::Wave,
		const std::initializer_list<ShotMode>& modes = { ShotMode::Circle },
		const Vector3& position = Vector3::Zero(),
		const Vector3& rotation = Vector3::Zero(),
		const Vector3& scale = DEFAULT_ENEMY_SCALE,
		const Vector3& direction = Vector3::Zero(),
		const Parameters& params = DEFAULT_STRONG_ENEMY_PARAMETERS,
		const ColorF& bulletcolor = DEFAULT_ENEMY_BULLETCOLOR,
		const float itemdroprate = DEFAULT_ITEMDROPRATE);
	~StrongEnemy();

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override;		// 更新(後)
	void Draw(void) const override;		// 描画
	void Uninit(void) override;			// 終了

	// 当たり判定系
	void OnTriggerEnter(ColliderComponent* other) override;
	void OnTriggerStay(ColliderComponent* other) override;
	void OnTriggerExit(ColliderComponent* other) override;

	void Shot(void) override;		// 射撃
	void DropItem(void) override;	// アイテムドロップ
	void ContactPlayer(Player* player) override;	// プレイヤーと接触

private:

};
