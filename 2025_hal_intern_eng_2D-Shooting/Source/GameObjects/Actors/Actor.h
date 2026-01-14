#pragma once
#include "GameObject.h"
#include "SliderFloat.h"
#include "Bullet/ShotPattern/IShotPattern.h"


// デフォルトパラメータ群
namespace {
	inline constexpr float DEFAULT_HEALTH = 100.0f;				// デフォルトの体力
	inline constexpr float DEFAULT_MAXHEALTH = 100.0f;			// デフォルトの最大体力
	inline constexpr float DEFAULT_ATK = 5.0f;					// デフォルトの攻撃力
	inline constexpr float DEFAULT_DEF = 3.0f;					// デフォルトの防御力
	inline constexpr float DEFAULT_PLAYER_SPEED = 300.0f;		// デフォルトの移動速度(プレイヤー)
	inline constexpr int DEFAULT_LIFESTOCK_AMOUNT = 3;			// 残機数

	inline constexpr Vector3 DEFAULT_PLAYER_SCALE = Vector3D<float>(50.f, 50.f, 1.f);
	inline constexpr float DEFAULT_SHOTCOOLTIME_PLAYER = 0.5f;		// 射撃クールタイム(プレイヤー)
	inline constexpr float DEFAULT_SHOTDURATIONTIME_PLAYER = 0.05f;	// 射撃持続時間(プレイヤー)

	inline constexpr float UNBEATABLE_TIME = 3.0f;				// 無敵時間
	inline constexpr float DEFAULT_RESPAWNTIME = 1.0f;			// リスポーン時間

	inline constexpr float DEFAULT_SHOTCOOLTIME_ENEMY = 3.0f;		// 射撃クールタイム(敵)
	inline constexpr float DEFAULT_SHOTDURATIONTIME_ENEMY = 0.5f;	// 射撃持続時間(敵)
	inline constexpr float DEFAULT_SHOTCOOLTIME_BOSS = 5.0f;		// 射撃クールタイム(敵)
	inline constexpr float DEFAULT_SHOTDURATIONTIME_BOSS = 0.35f;	// 射撃持続時間(敵)
	inline constexpr float DEFAULT_HURTCOOLTIME = 1.0f;		// デフォルトのダメージクールタイム

	inline static constexpr float DAMAGE_SHAKE_INTENSITY = 5.f;		// ダメージを受けた時の自身のシェイクの強さ
	inline static constexpr float DAMAGE_SHAKE_DURATION = 0.15f;	// ダメージを受けた時の自身のシェイクの強さ
}
/*
* @brief	射撃タイマー構造体
*/
struct ShotTimer
{
	float m_CooldownTime;		// 射撃一回ごとのクールタイム
	float m_CooldownTimer;		// 射撃クールタイマー計測用
	float m_DurationTime;		// 射撃時間
	float m_DurationTimer;		// 射撃時間計測用(数秒かけて発射するものに使用)
	float m_LifeTimer;			// 生存時間計測用

	// プレイヤーのみ使用
	const float m_HurtCoolTime;		// ダメージを受けた際のクールタイム
	float m_HurtCoolTimer;			// ダメージを受けた際のタイマー
	float m_Unbeatabletimer;		// 無敵時間のタイマー
	float m_UnbeatableTime;			// 無敵時間
	float m_RespawnTime;			// リスポーン時間
	float m_RespawnTimer;			// リスポーンタイマー
	float m_ColorToggleTimer;		// 色反転タイマー

	ShotTimer(const float cooltime = DEFAULT_SHOTCOOLTIME_ENEMY, const float durationtime = DEFAULT_SHOTDURATIONTIME_ENEMY, const float hurtcooltime = DEFAULT_HURTCOOLTIME, const float unbeatabletime = UNBEATABLE_TIME, const float respawntime = DEFAULT_RESPAWNTIME)
		: m_CooldownTime(cooltime)
		, m_CooldownTimer(0.0f)
		, m_DurationTime(durationtime)
		, m_DurationTimer(0.0f)
		, m_HurtCoolTime(hurtcooltime)
		, m_HurtCoolTimer(0.0f)
		, m_Unbeatabletimer(0.0f)
		, m_UnbeatableTime(unbeatabletime)
		, m_ColorToggleTimer(0.0f)
		, m_LifeTimer(0.0f)
		, m_RespawnTime(respawntime)
		, m_RespawnTimer(0.0f)
	{
	}
};

/*
* @brief	パラメータ構造体
* @details	Actorのパラメータをまとめた構造体
*/
struct Parameters
{
	SliderFloat m_Health;	// 体力
	float m_ATK;			// 攻撃力
	float m_DEF;			// 防御力
	float m_Speed;			// 移動速度
	float m_BulletSpeed;	// 弾の速度
	int m_BulletCount;		// 発射した弾数(命名用)
	bool m_IsDead;			// 死亡フラグ
	int m_ShotModeIndex;	// 現在の射撃モードインデックス
	ShotTimer m_ShotTimer;	// 射撃タイマー
	ColorF m_Color;			// 色

	Parameters(const float health, const float maxhealth,
		const float atk,
		const float def,
		const float speed,
		const float bulletspeed,
		const float cooltime,
		const float durationtime,
		const ColorF& color)
		: m_Health(health, maxhealth)
		, m_ATK(atk)
		, m_DEF(def)
		, m_Speed(speed)
		, m_BulletCount(0)
		, m_IsDead(false)
		, m_BulletSpeed(bulletspeed)
		, m_ShotTimer(cooltime, durationtime)
		, m_ShotModeIndex(0)
		, m_Color(color)
	{
	}

	~Parameters() = default;
};




/**
* @brief	Actor クラス
* @details	ゲーム内のキャラクターの基底クラス(このクラスが実態を持つことはない)
* @author	赤根　和樹
* @date		2025-10-02
*/
class Actor : public GameObject
{
public:
	virtual ~Actor();

	// 射撃モード
	enum class ShotMode
	{
		None = -1,	// 射撃しない
		Single,		// シングルショット
		Wide,		// ワイド(扇形)ショット
		Circle,		// サークルショット
		Spiral,		// スパイラルショット
		Laser,		// レーザーショット
		//Missile,	// ミサイルショット

		MODE_MAX
	};
	virtual void Init(void) override = 0;			// 初期化
	virtual void Update(void) override = 0;			// 更新
	virtual void LateUpdate(void) override = 0;		// 更新(後)
	virtual void Draw(void) const override = 0;		// 描画
	virtual void Uninit(void) override = 0;			// 終了

	// 当たり判定系(ここでは実装しないので純粋仮想)
	virtual void OnTriggerEnter(ColliderComponent* other) override = 0;
	virtual void OnTriggerStay(ColliderComponent* other) override = 0;
	virtual void OnTriggerExit(ColliderComponent* other) override = 0;

	// パラメータ系のゲッター
	virtual SliderFloat* GetHealth(void) { return &m_Parameters.m_Health; }
	virtual const float GetATK(void) const { return m_Parameters.m_ATK; }
	virtual void SetATK(const float atk) { m_Parameters.m_ATK = atk; }
	virtual const float GetDEF(void) const { return m_Parameters.m_DEF; }
	virtual void SetDEF(const float def) { m_Parameters.m_DEF = def; }
	virtual const float GetSpeed(void) const { return m_Parameters.m_Speed; }
	virtual void SetSpeed(const float speed) { m_Parameters.m_Speed = speed; }
	virtual const float GetBulletSpeed(void) const { return m_Parameters.m_BulletSpeed; }
	virtual void SetBulletSpeed(const float speed) { m_Parameters.m_BulletSpeed = speed; }
	virtual const Vector3D<float>& GetDirection(void) const { return m_Direction; }
	virtual void SetDirection(const Vector3D<float> direction) { m_Direction = direction; }
	virtual int GetBulletCount(void) const { return m_Parameters.m_BulletCount; }
	virtual void SetBulletCount(const int count) { m_Parameters.m_BulletCount = count; }
	virtual bool GetIsShooting(void) const { return m_IsShooting; }
	virtual void SetIsShooting(const bool isShooting) { m_IsShooting = isShooting; }
	virtual void AddShotPattern(const std::initializer_list<ShotMode>& modes, const ColorF& bulletcolor) { RegisterShotPattern(modes, bulletcolor); }
	virtual void AddShotPattern(const ShotMode mode) { RegisterShotPattern(std::initializer_list<ShotMode>{mode}, m_BulletColor); }
	virtual Vector3 GetShotDirection(void) const { return m_ShotDirection; }
	virtual Vector2 GetShotDirection2D(void) const { return Vector2(m_ShotDirection.x, m_ShotDirection.y); }
	virtual void SetShotDirection(const Vector3 direction) { m_ShotDirection = direction; }
	virtual inline ShotMode GetShotMode() const { return static_cast<ShotMode>(m_Parameters.m_ShotModeIndex); }
	virtual int GetCurrentShotLevel(void) const;
	virtual void SetCurrentShotLevel(const int level);

	void ResetShotMode() noexcept;
	void SetShotLevel(_In_ const ShotMode In_Mode, _In_ const int In_Level) noexcept;

	std::vector<std::pair<ShotMode,int>> GetAllShotPatternData() const noexcept;


	virtual void Move(const float deltatime) = 0;	// 移動
	virtual void Shot(void) = 0;					// 射撃

protected:
	// コンストラクタ：最小HPは0固定なので引数に与えない
	Actor(const String& name,
		const std::initializer_list<ShotMode>& modes,
		const Vector3D<float>& position,
		const Vector3D<float>& rotation,
		const Vector3D<float>& scale,
		const Vector3D<float>& direction,
		const Parameters& params,
		const Vector3& spawnposition,
		const ColorF& bulletcolor);

	virtual void HandleLifeState(void) = 0;	// 体力状態の処理
	virtual void HandleShooting(void) = 0;	// 射撃の処理(必要に応じて派生先で実装)
	virtual void RegisterShotPattern(const std::initializer_list<ShotMode>& modes, const ColorF& bulletcolor);

	Vector3 m_Direction;		// 移動方向
	Vector3 m_ShotDirection;	// 射撃方向
	Vector3 m_SpawnPosition;	// 出現位置
	Parameters m_Parameters;
	std::array<std::unique_ptr<IShotPattern>, static_cast<size_t>(ShotMode::MODE_MAX)> m_ShotPatterns;	// 攻撃方法
	ColorF m_BulletColor;		// 弾の色

	bool m_IsShooting;			// 射撃中かどうか
};


namespace {
	inline constexpr float DEFAULT_ENEMY_HEALTH = 15.0f;
	inline constexpr float DEFAULT_ENEMY_ATK = 10.0f;
	inline constexpr float DEFAULT_ENEMY_DEF = 3.0f;
	inline constexpr float DEFAULT_ENEMY_SPEED = 150.0f;
	inline constexpr ColorF DEFAULT_ENEMY_COLOR = ColorF(0.0f, 0.0f, 0.0f, 1.0f); // 敵のデフォルトカラーは黒

	inline constexpr float NORMAL_ENEMY_ATK = 15.0f;
	inline constexpr float NORMAL_ENEMY_HEALTH = 40.0f;

	inline constexpr float STRONG_ENEMY_HEALTH = 200.0f;
	inline constexpr float STRONG_ENEMY_ATK = 15.0f;
	inline constexpr float STRONG_ENEMY_SPEED = 50.0f;

	inline constexpr float DEFAULT_BOSS_HEALTH = 300.0f;
	inline constexpr float DEFAULT_BOSS_ATK = 3.0f;
	inline constexpr float DEFAULT_BOSS_DEF = 3.0f;
	inline constexpr float DEFAULT_BOSS_SPEED = 200.0f;

	static constexpr float DEFAULT_BULLETSPEED_ENEMY = 150.0f;		// デフォルトの弾の速度(敵)
	inline constexpr Vector3 DEFAULT_ENEMY_SCALE = Vector3(50.0f, 50.0f, 1.0f); // スケール
	inline const Parameters DEFAULT_ENEMY_PARAMETERS = Parameters(DEFAULT_ENEMY_HEALTH, DEFAULT_ENEMY_HEALTH, DEFAULT_ENEMY_ATK, DEFAULT_ENEMY_DEF, DEFAULT_ENEMY_SPEED, DEFAULT_BULLETSPEED_ENEMY, DEFAULT_SHOTCOOLTIME_ENEMY, DEFAULT_SHOTDURATIONTIME_ENEMY, DEFAULT_ENEMY_COLOR);
	inline const Parameters DEFAULT_NORMAL_ENEMY_PARAMETERS = Parameters(NORMAL_ENEMY_HEALTH, NORMAL_ENEMY_HEALTH, NORMAL_ENEMY_ATK, DEFAULT_ENEMY_DEF, DEFAULT_ENEMY_SPEED, DEFAULT_BULLETSPEED_ENEMY, DEFAULT_SHOTCOOLTIME_ENEMY, DEFAULT_SHOTDURATIONTIME_ENEMY, DEFAULT_ENEMY_COLOR);
	inline const Parameters DEFAULT_STRONG_ENEMY_PARAMETERS = Parameters(STRONG_ENEMY_HEALTH, STRONG_ENEMY_HEALTH, STRONG_ENEMY_ATK, DEFAULT_ENEMY_DEF, STRONG_ENEMY_SPEED, DEFAULT_BULLETSPEED_ENEMY, DEFAULT_SHOTCOOLTIME_ENEMY, DEFAULT_SHOTDURATIONTIME_ENEMY, DEFAULT_ENEMY_COLOR);
	inline const Parameters DEFAULT_BOSS_PARAMETERS = Parameters(DEFAULT_BOSS_HEALTH, DEFAULT_BOSS_HEALTH, DEFAULT_BOSS_ATK, DEFAULT_BOSS_DEF, DEFAULT_BOSS_SPEED, DEFAULT_BULLETSPEED_ENEMY, DEFAULT_SHOTCOOLTIME_BOSS, DEFAULT_SHOTDURATIONTIME_BOSS, DEFAULT_ENEMY_COLOR);
}
