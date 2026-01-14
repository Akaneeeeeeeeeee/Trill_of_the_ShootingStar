#pragma once
#include "EnemyBase.h"
#include "Bullet/ShotPattern/SpiralShot.h"

// =============================
//  前方宣言
// =============================
class BossHpBar;

namespace {

	inline constexpr ColorF DEFAULT_BOSS_COLOR = ColorF(0.0f, 0.0f, 0.0f, 1.0f); // 敵のデフォルトカラーは黒

	inline constexpr Vector3 DEFAULT_BOSS_SCALE = Vector3(125.0f, 125.0f, 1.0f); // スケール

}

/*
* @brief	BossEnemy クラス
* @details	ボス敵キャラクター
* @author	赤根　和樹
* @date		2025-10-06
*/
class BossEnemy final : public EnemyBase
{
public:
	enum Phase
	{
		Entrance,		// 登場演出
		MoveAndShoot,	// 通常行動
		Summon,			// 敵召喚
		Rage,			// 体力減少後の暴走フェーズ
	};

	enum MoveType
	{
		Linear,		// 直線移動
		Diamond,	// 菱形移動
		Cross,		// 十字移動
		Spiral,		// 中心に向かって渦巻く移動

		MAX
	};

	BossEnemy(const String& name,
		const int stagecount,
		const int phasecount,
		const BossEnemy::MoveType movetype = MoveType::Linear,
		const std::initializer_list<ShotMode>& modes = { ShotMode::Spiral },
		const Vector3& position = Vector3::Zero(),
		const Vector3& rotation = Vector3::Zero(),
		const Vector3& scale = DEFAULT_BOSS_SCALE,
		const Vector3& direction = Vector3::Zero(),
		const Parameters& params = DEFAULT_BOSS_PARAMETERS,
		const ColorF& bulletcolor = DEFAULT_ENEMY_BULLETCOLOR,
		const float itemdroprate = DEFAULT_ITEMDROPRATE);
	~BossEnemy();


	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override;		// 更新(後)
	void Draw(void) const override;		// 描画
	void Uninit(void) override;			// 終了
	void Destroy() override;

	void SetHealthBar(BossHpBar* pHealthBar) { m_pHealthBar = pHealthBar; }

	// 当たり判定系
	void OnTriggerEnter(ColliderComponent* other) override;
	void OnTriggerStay(ColliderComponent* other) override;
	void OnTriggerExit(ColliderComponent* other) override;

	void Move(const float deltatime) override;		// 移動
	void Shot(void) override;						// 射撃
	void DropItem(void) override;					// アイテムドロップ
	void HandleSummon(void);						// 召喚
	void HandleShooting(void) override;				// 射撃制御
	void ContactPlayer(Player* pPlayer) override;	// プレイヤー接触時

private:

	void ChangeShotPatternMoveType(_In_ const BossEnemy::MoveType In_Movetype); // 射撃パターンの移動タイプ変更

	bool TryChangeShotMode(_In_ const ShotMode In_Mode); // 射撃モード変更

private:
	BossEnemy::MoveType m_BossMoveType;
	BossHpBar* m_pHealthBar;
	Phase m_CurrentPhase;

	std::array<Vector3, 4> m_DiamondPoints{};
	int m_CurrentDiamondIndex;
	std::vector<Vector3> m_CrossPoints{};
	int m_CurrentCrossIndex;
	Vector3 m_SpiralCenter = Vector3::Zero();
	float m_SpiralAngle = 0.0f;
	float m_SpiralRadius = 0.0f;
	float m_SpiralAngularSpeed = Math::TwoPiF; // 調整用
	float m_SpiralRadiusSpeed = 20.0f;  // 調整用


	float m_PhaseTimer;
	float m_SummonTimer;
	float m_SummonTime;
	int m_SummonCount;
	float m_MovePhaseTimer;
	float m_MovePhaseTime;
	bool m_IsEntranced;				// 一度画面内に入ったら画面から出ないようにする
};
