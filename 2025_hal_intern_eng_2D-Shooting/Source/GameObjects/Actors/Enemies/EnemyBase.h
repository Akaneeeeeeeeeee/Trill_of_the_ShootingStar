#pragma once
#include "Actor.h"
#include "SceneController.h"
#include "ATK_PowerUpItem.h"
#include "DEF_PowerUpItem.h"
#include "LifeStock_RecoveryItem.h"
#include "HP_RecoveryItem.h"
#include "RandomModule.h"

namespace {
	inline constexpr ColorF DEFAULT_ENEMY_BULLETCOLOR = Palette::Bisque;	// デフォルトの敵弾色
	inline constexpr float DEFAULT_ITEMDROPRATE = 0.1f;				// デフォルトのアイテムドロップ率(10%)
	inline constexpr float cx_ShotInterval = DEFAULT_SHOTDURATIONTIME_ENEMY / 100.0f; // 射撃間隔
}


/*
* @brief	EnemyBase クラス
* @details	敵キャラクターの基底クラス(このクラスが実態を持つことはない)
* @author	赤根　和樹
* @date		2025-10-02
*/
class EnemyBase : public Actor
{
public:
	// 移動タイプ
	enum class MoveType
	{
		None = -1,
		Linear,		// 直線移動
		Zigzag,		// ジグザグに移動
		Circle,		// 円を描くように移動
		Wave,		// 上下に波打つように移動(サインカーブ)
		Eight,		// 8の字を描くように移動
		Boss,		// ボス専用移動パターン

		MAX
	};

	virtual ~EnemyBase() {};

	virtual void Init(void) override;				// 初期化
	virtual void Update(void) override;				// 更新
	virtual void LateUpdate(void) override;			// 更新(後)
	virtual void Draw(void) const override = 0;		// 描画
	virtual void Uninit(void) override = 0;			// 終了

	virtual void Destroy(void) override;			// 破棄

	// 当たり判定系(ここでも実装しないので純粋仮想)
	void OnTriggerEnter(ColliderComponent* other) override = 0;
	void OnTriggerStay(ColliderComponent* other) override = 0;
	void OnTriggerExit(ColliderComponent* other) override = 0;

	virtual void Move(const float deltatime) override;	// 移動
	virtual void Shot(void) override = 0;			// 射撃
	virtual void ContactPlayer(Player* player) = 0;			// プレイヤーと接触
	virtual void DropItem(void) = 0;				// アイテムドロップ

protected:
	// コンストラクタ(インスタンス化しないのでprotected)
	EnemyBase(const String& name,
		const int stagecount,
		const int phasecount,
		const MoveType movetype,
		const std::initializer_list<ShotMode> modes,
		const float itemdroprate,
		const Vector3& position,
		const Vector3& rotation,
		const Vector3& scale,
		const Vector3& direction,
		const Parameters& params,
		const ColorF& bulletcolor);

	virtual void HandleLifeState(void) override;	// 体力状態の処理
	virtual void HandleShooting(void) override;		// 射撃の処理
	virtual void GiveShotPattern(void);				// 射撃パターンの付与
	virtual void AdjustParameters(void);			// パラメータの調整

	EnemyBase::MoveType m_MoveType;			// 移動タイプ
	Player* m_pPlayer = nullptr;	// プレイヤーのポインタ
	int m_StageCount;				// ステージ番号
	int m_PhaseCount;				// フェーズ番号
	std::unique_ptr<RandomModule> m_pRandomModule;	// 乱数生成モジュール
	float m_ItemDropRate;		// アイテムドロップ率

	inline static constexpr float DEAD_FLASH_DURATION = 0.1f;			// 死亡時のフラッシュの長さ
	static constexpr const char32_t* ENEMY_PATH = U"Objects/Enemies/";
};


