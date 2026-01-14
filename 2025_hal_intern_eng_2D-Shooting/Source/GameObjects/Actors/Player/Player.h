#pragma once
#include "Actor.h"
#include "Bullet/ShotPattern/SingleShot.h"
#include "DrawRenderer.h"
#include "ButtonTutorial.h"

class ItemBase;
class LifeStockController;

namespace {
	inline constexpr float DEFAULT_BULLET_SPEED_PLAYER = 450.0f;	// デフォルトの弾の速度(プレイヤー)
	inline const std::initializer_list<Actor::ShotMode> DEFAULT_PLAYER_SHOTMODE
#ifdef _DEBUG
		= { Actor::ShotMode::Single/*, Actor::ShotMode::Wide, Actor::ShotMode::Circle, Actor::ShotMode::Spiral, Actor::ShotMode::Laser*/ }; // デフォルトの射撃モード
#else
		= { Actor::ShotMode::Single }; // デフォルトの射撃モード
#endif

	inline constexpr ColorF DEFAULT_PLAYER_COLOR = Palette::Blue;	// デフォルトのプレイヤー色
	inline const Parameters DEFAULT_PLAYER_PARAMETERS =
		Parameters(DEFAULT_HEALTH, DEFAULT_MAXHEALTH, DEFAULT_ATK, DEFAULT_DEF, DEFAULT_PLAYER_SPEED, DEFAULT_BULLET_SPEED_PLAYER, DEFAULT_SHOTCOOLTIME_PLAYER, DEFAULT_SHOTDURATIONTIME_PLAYER, DEFAULT_PLAYER_COLOR);

	inline constexpr float DAMAGE_HITSTOP_DURATION = 0.1f;			// ダメージを受けた時のヒットストップの長さ

	inline constexpr float DEAD_CAMERA_SHAKE_INTENSITY = 20.f;		// 死亡時のカメラシェイクの強さ
	inline constexpr float DEAD_CAMERA_SHAKE_DURATION = 0.25f;		// 死亡時のカメラシェイクの強さ
	inline constexpr float DEAD_HITSTOP_DURATION = 0.25f;			// 死亡時のヒットストップの長さ
}

/**
* @brief	Player クラス
* @details プレイヤーキャラクターのクラス
* @author	赤根　和樹
* @date		2025-10-02
*/
class Player final : public Actor
{
public:
	Player(const String& name,
		const std::initializer_list<ShotMode>& modes = DEFAULT_PLAYER_SHOTMODE,
		const Vector3D<float>& position = Vector3D<float>::Zero(),
		const Vector3D<float>& rotation = Vector3D<float>::Zero(),
		const Vector3D<float>& scale = DEFAULT_PLAYER_SCALE,
		const Vector3D<float>& direction = Vector3D<float>::Zero(),
		const Parameters& params = DEFAULT_PLAYER_PARAMETERS,
		const ColorF& bulletcolor = Palette::Aqua);
	~Player();

	enum State
	{
		IDLE,		// 通常状態
		MOVING,		// 移動状態
		HURTING,	// ダメージを受けている状態
		INVISIBLE,	// 無敵状態
		DEAD,		// 死亡状態
		SPAWNING,	// スポーン中
	};

	static Player* ThisIsMe(void);

	void Init(void) override;		// 初期化
	void Update(void) override;		// 更新
	void LateUpdate(void) override;	// 更新(後)
	void Draw(void) const override;	// 描画
	void Uninit(void) override;		// 終了

	void Destroy() override;

	void OnTriggerEnter(ColliderComponent* other) override;		// 当たり判定開始
	void OnTriggerStay(ColliderComponent* other) override;		// 当たり判定中
	void OnTriggerExit(ColliderComponent* other) override;		// 当たり判定終了

	void Move(const float deltatime) override;		// 移動
	void Shot(void) override;						// 射撃
	bool GetUnbeatable(void) const { return m_IsUnbeatable; }	// 無敵状態かどうか
	void SetUnbeatable(const bool unbeatable) { m_IsUnbeatable = unbeatable; }	// 無敵状態の設定
	void ChangePlayerColor(const ColorF& color);	// プレイヤーの色を変更

	inline int GetLifeStock() const { return m_LifeStock; }	// 残機数の取得
	inline void SetLifeStock(_In_ int In_Stock) { m_LifeStock = In_Stock; }		// 残機数の設定
	inline void AddLifeStock(_In_ int In_Stock) { m_LifeStock += In_Stock; }	// 残機数の加算

	void SendSpriteCBuffer() const;

private:
	void HandleInput(void);			// 入力の処理
	void CoolDownUnbeatableTimer(const float deltaTime);	// 無敵状態の処理
	void HandleMovement(const float deltatime);				// 移動の処理
	void HandleShooting(void) override;				// 射撃の処理
	float CalcShotCoolTime(void);					// 射撃クールタイムの計算
	void HandleLifeState(void) override;			// 残機状態の処理
	void Respawn(void);								// リスポーン処理
	void Unbeatable(void);								// 無敵化処理
	void HealthBarUpdate();									// 体力の更新
	void SpriteUpdate();									// スプライトの更新
	void StartRespawn(void);							// リスポーン開始
	void StartUnbeatable(void);							// 無敵化開始

	int m_LifeStock;				// 残機数
	bool m_IsHurting;				// ダメージを受けているかどうか
	bool m_IsUnbeatable;			// 無敵状態かどうか
	bool m_IsRespawning;			// リスポーン中かどうか
	Vector3 m_DeadPosition;		// リスポーン開始時の位置

	// プレイヤーのスプライト
	class RectComponent* m_Sprite;		// スプライト
	float m_SpriteOffset = 0.f;			// UVのオフセット
	bool m_IsCountUp = true;			// カウントアップかどうか
	CBuffer<Float4> m_SpriteCBuffer;	// 定数バッファ

	// HPバー
	class HealthBarController* m_HealthBar;
	float m_OldHealth;

	LifeStockController* m_LS;

	// HPの表示位置と大きさ
	inline static constexpr Float3 HP_SCALE = Float3(200.f, 100.f, 0.f);
	inline static constexpr Float3 HP_POS = Float3(-WIDTH_HALF + (HP_SCALE.x * 0.6f), HEIGHT_HALF - (HP_SCALE.y * 0.5f) - ButtonTutorial::HEIGHT, 0.f);

	inline static constexpr Float3 HP_BAR_OFFSET = Float3(22.5f, 0.f, 0.f);
	inline static constexpr Float3 HP_BAR_SCALE = HP_SCALE * 0.7f;

	inline static constexpr uint IDLE_SPRITE_AMOUNT = 5U;		// 通常時スプライトの分割数
	inline static constexpr float IDLE_SPRITE_SPEED = 20.f;		// 通常時のアニメスピード

	inline static constexpr float DEATH_VIBRATION_INTENSITY = 0.5f;
	inline static constexpr float DEATH_VIBRATION_DURATION = 0.5f;
	inline static constexpr float DAMAGE_VIBRATION_INTENSITY = 0.2f;
	inline static constexpr float DAMAGE_VIBRATION_DURATION = 0.25f;
	inline static constexpr XInputVibration SHOT_VIBRATION_INTENSITY = { 0.f, 0.01f };
	inline static constexpr float SHOT_VIBRATION_DURATION = 0.02f;

	static Player* m_ThisPointer;
};
