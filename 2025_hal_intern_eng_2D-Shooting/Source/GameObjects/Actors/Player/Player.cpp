#include "Player.h"
#include "Camera.h"
#include "GameDataManager.h"
#include "RectComponent.h"
#include "Controller.h"
#include "SceneController.h"
#include "Bullet/Bullet.h"
#include "KeyConfig.h"
#include "CircleCollider.h"
#include "HP_RecoveryItem.h"
#include "LifeStock_RecoveryItem.h"
#include "ATK_PowerUpItem.h"
#include "DEF_PowerUpItem.h"
#include "Times.h"
#include "ObjectShake.h"
#include "HealthBarController.h"
#include "LifeStockController.h"
#include "Textures.h"
#include "Obstacles/Obstacle.h"
#include "AttackModeUI.h"

namespace {
	inline constexpr float DEFAULT_HURT_COOLTIME = 10.0f;	// ダメージを受けた際のクールタイム
	inline constexpr Vector3 DEFAULT_RESPAWN_POSITION = Vector3(-WIDTH_HALF / 2, HEIGHT_HALF, 0.0f);	// リスポーン位置
	inline constexpr Vector3 DEFAULT_PLAYER_POSITION = Vector3(-400.0f, 0.0f, 0.0f);					// プレイヤー初期位置
	inline constexpr float DEFAULT_SHOTLEVEL_COEFFICIENT = 0.15f;		// 射撃レベル係数(クールタイムの計算に使用)
	inline constexpr float cx_PlayerSpiralShot_AttenuationRate = 0.5f;	// スパイラルショットの減衰率
}

Player* Player::m_ThisPointer = nullptr;

Player* Player::ThisIsMe(void)
{
	return m_ThisPointer;
}

/*
* @brief	コンストラクタ
* @details	現状は名前の設定のみ
* @author	赤根　和樹
* @date		2025-10-02
*/
Player::Player(const String& name,
	const std::initializer_list<ShotMode>& modes,
	const Vector3D<float>& position,
	const Vector3D<float>& rotation,
	const Vector3D<float>& scale,
	const Vector3D<float>& direction,
	const Parameters& params,
	const ColorF& bulletcolor)
	: Actor(name, modes, position, rotation, scale, direction, params, position, bulletcolor),
	m_LifeStock(DEFAULT_LIFESTOCK_AMOUNT),
	m_IsHurting(false),
	m_IsUnbeatable(true),
	m_IsRespawning(false),
	m_DeadPosition(Vector3::Zero()),
	m_OldHealth(0.f),
	m_SpriteCBuffer(CBuffer<Float4>(10U, Float4::Zero()))
{
	StartRespawn();
	m_ThisPointer = this;
}


Player::~Player()
{
}

/*
* @brief	初期化
* @details	各種パラメータの初期化、コンポーネントの追加
*/
void Player::Init(void)
{
	const auto SCENE = SceneController::GetInstance().GetCurrentScene();

	// 描画コンポーネントの追加
	std::function<void()> SendCbuffer = std::bind(&Player::SendSpriteCBuffer, this);
	m_Sprite = this->AddComponent<RectComponent>(U"PlayerRect", 10U, LayerGroup_Midground, Textures::Load(U"Objects/Player/idle.png"));
	m_Sprite->ChangeShader(U"ChangeUV");
	m_Sprite->GetGameObject()->SetCallCBufferFunc(SendCbuffer);

	const auto collider = this->AddComponent<CircleCollider>(U"PlayerCollider", 0U,ColliderTag::Player);
	collider->SetRadiusRate(0.9f);

	m_ShotDirection = Vector3::Right();
	m_Parameters.m_ShotModeIndex = 0;

	auto SaveData = GameDataManager::GetInstance().GetSaveData();
	// パラメータのロード
	m_LifeStock = SaveData.PlayerLife;
	m_Parameters.m_Health = m_OldHealth = SaveData.PlayerHP;
	m_Parameters.m_ATK = SaveData.PlayerAttackDamage;
	m_Parameters.m_DEF = SaveData.PlayerDefense;
	ResetShotMode(); // 射撃モードのリセット
	for (auto& itr : SaveData.PlayerShotModes)
	{
		AddShotPattern(itr.first);
		SetShotLevel(itr.first, itr.second);
	}

	// HPの表示
	auto obj = SCENE->CreateGameObject<GameObject>(U"Player HP BG", HP_POS, Float3::Zero(), HP_SCALE);
	obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_UI, Textures::Load(U"UI/Status/hp_player_bg.png"));
	m_HealthBar = SCENE->CreateGameObject<HealthBarController>(U"Player Bar Controller", HP_POS + HP_BAR_OFFSET, Float3::Zero(), HP_BAR_SCALE);
	m_HealthBar->GetMainRect()->SetTexture(Textures::Load(U"UI/Status/hp_player.png"));
	m_HealthBar->GetDummyRect()->SetTexture(Textures::Load(U"UI/Status/hp_player_dummy.png"));

	// 残機の表示
	const float SIZE = LifeStockController::ICON_SIZE;
	const Float3 POS(-WIDTH_HALF + SIZE * 2.f, -HEIGHT_HALF + SIZE, 0.f);
	m_LS = SCENE->CreateGameObject<LifeStockController>(this, POS);

	// 攻撃モードの表示
	SCENE->CreateGameObject<AttackModeUI>(this);
}

/*
* @brief	更新
* @details	各コンポーネントの更新
*/
void Player::Update(void)
{
	// デルタタイムの取得
	float deltaTime = static_cast<float>(Times::DeltaTime());

	HandleInput();
	// 移動処理
	HandleMovement(deltaTime);
	// 射撃処理
	HandleShooting();
	// 残機状態の処理
	HandleLifeState();
	// 無敵状態の処理
	//HandleInvincibleState(deltaTime);

	Respawn();
	Unbeatable();

	HealthBarUpdate();
	SpriteUpdate();

	GameObject::Update();
}

/*
* @brief	更新(後)
*/
void Player::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
* @details	RenderManagerに登録する形ならここでは何もしない
*/
void Player::Draw(void) const
{
}

/*
* @brief	終了
* @details	各コンポーネントの終了処理、メモリ解放
*/
void Player::Uninit(void)
{
	GameObject::Uninit();

	if (m_ThisPointer == this)
		m_ThisPointer = nullptr;
}

/*
* @brief	移動
* @details	入力に応じて移動
* @remark	移動方向の正規化、速度とデルタタイムを考慮して移動
*/
void Player::Move(const float deltatime)
{
	if (m_Direction.x != 0.0f || m_Direction.y != 0.0f)
	{
		Vector3 pos = GetPosition();

		// 無敵状態のときは指定秒数で移動
		SetPosition(pos + m_Direction * m_Parameters.m_Speed * deltatime);

		// 画面外に出ないように制限
		pos = GetPosition();
		pos.x = Math::Clamp(pos.x, -WIDTH_HALF + GetScale().x * 0.5f, WIDTH_HALF - GetScale().x * 0.5f);
		pos.y = Math::Clamp(pos.y, -HEIGHT_HALF + GetScale().y * 0.5f, HEIGHT_HALF - GetScale().y * 0.5f);
		SetPosition(pos);
	}
}

/*
* @brief	射撃
*/
void Player::Shot(void)
{
	if(m_ShotPatterns[m_Parameters.m_ShotModeIndex])
	{
		m_ShotPatterns[m_Parameters.m_ShotModeIndex]->Shot(this);
	}
	else {
		// 空撃ちのSE入れるならここ
	}
}


/*
* @brief	当たり判定(開始)
* @details	アイテム取得、ダメージ処理
* @remark	アイテム取得時はパラメータを変更、弾に当たった場合はダメージ計算(防御力を考慮)
* @remark	無敵状態ならダメージは受けないがアイテムは取得できる
*/
void Player::OnTriggerEnter(ColliderComponent* other)
{
	GameObject* obj = other->GetGameObject();

	// アイテムか弾かで処理を分ける
	if (ItemBase* item = dynamic_cast<ItemBase*>(obj))
	{
		item->SetActor(this);
	}
	else if (auto bullet = dynamic_cast<Bullet*>(obj))
	{
		// 無敵状態or自分の弾ならダメージを受けない
		if (m_IsUnbeatable) { return; }
		if (bullet->GetBulletTag() == Bullet::BulletTag_Player) { return; }

		// ダメージ計算(防御力を考慮)
		float damage = bullet->GetDamage() - m_Parameters.m_DEF / 2;
		m_Parameters.m_Health.AddCurrent(-damage);

		// 演出
		SceneController::GetInstance().PlayHitStop(DAMAGE_HITSTOP_DURATION);
		PlayShake(DAMAGE_SHAKE_INTENSITY, DAMAGE_SHAKE_DURATION);
		ControllerManager::GetInstance().GetController(0U)->PlayVibration(DAMAGE_VIBRATION_INTENSITY, DAMAGE_VIBRATION_DURATION);
		// 仕様にないので現状はダメージを受けたら無敵状態にはしない(死んだときのみ)
		//m_IsHurting = true;
		//m_HurtCoolTime = DEFAULT_HURT_COOLTIME;
		//m_IsUnbeatable = true;
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::Hit);
	}
	else if (Obstacle* obstacle = dynamic_cast<Obstacle*>(obj))
	{
		// 無敵状態or死亡状態ならダメージを受けない
		if (m_IsUnbeatable || m_Parameters.m_IsDead) { return; }
		// ダメージ計算(防御力を考慮)
		float damage = obstacle->GetDamage() - m_Parameters.m_DEF / 2;
		m_Parameters.m_Health.AddCurrent(-damage);
		// 演出
		SceneController::GetInstance().PlayHitStop(DAMAGE_HITSTOP_DURATION);
		PlayShake(DAMAGE_SHAKE_INTENSITY, DAMAGE_SHAKE_DURATION);
	}
}

/*
* @brief	当たり判定(継続)
*/
void Player::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

/*
* @brief	当たり判定(終了)
*/
void Player::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}

/*
* @brief	プレイヤーの色を変更
*/
void Player::ChangePlayerColor(const ColorF& color)
{
	m_Sprite->ChangeColor(color);
}

/*
* @brief	無敵状態の処理
* @details	無敵状態のクールタイムを減少させ、0以下になったら無敵状態を解除
*/
void Player::CoolDownUnbeatableTimer(const float deltaTime)
{
	if (m_IsUnbeatable)
	{
		// クールタイムを減少
		m_Parameters.m_ShotTimer.m_HurtCoolTimer -= deltaTime;
		// クールタイムが0以下になったら無敵状態を解除
		if (m_Parameters.m_ShotTimer.m_HurtCoolTimer <= 0.0f)
		{
			m_IsUnbeatable = false;
			m_Parameters.m_ShotTimer.m_HurtCoolTimer = 0.0f;
		}
	}
}

/*
* @brief	移動の処理
* @details	移動入力がある場合は移動
*/
void Player::HandleMovement(const float deltatime)
{
	// 入力がある場合のみ移動
	if (m_Direction.lengthSq() > 0.0f && KeyConfig::canMove)
		this->Move(deltatime);
}

/*
* @brief	入力の処理
*/
void Player::HandleInput(void)
{
	// プレイヤーが死亡状態またはリスポーン中なら入力無効
	if (m_Parameters.m_IsDead) return;

	// x,yに -1 ～ 1 の範囲で移動入力を取得
	Vector2 moveInput = KeyConfig::GetMoveDirection();

	// ↑←↓→の優先順位で入力を反映
	if (KeyUp.pressed())
	{
		moveInput.y = -1.0f;
	}
	else if (KeyDown.pressed())
	{
		moveInput.y = 1.0f;
	}

	if (KeyLeft.pressed())
	{
		moveInput.x = -1.0f;
	}
	else if (KeyRight.pressed())
	{
		moveInput.x = 1.0f;
	}

	// 入力なしの場合はゼロベクトル
	if (moveInput == Vector2::Zero())
	{
		m_Direction = Vector3::Zero();
	}
	else
	{
		m_Direction = Vector3(moveInput, 0.0f);
	}

	// 射撃モード変更入力
	if (KeyConfig::IsChangeAttack())
	{
		if (m_ShotPatterns.size() == 0) { return; }

		int nextIndex = m_Parameters.m_ShotModeIndex;

		// 空の攻撃パターンをスキップ
		for (int i = 0; i < m_ShotPatterns.size(); ++i)  // 最大で一周
		{
			nextIndex = (nextIndex + 1) % m_ShotPatterns.size();
			if (m_ShotPatterns[nextIndex] != nullptr)  // 有効なパターンがあれば確定
			{
				m_Parameters.m_ShotModeIndex = nextIndex;
				break;
			}
		}
	}
}

/*
* @brief	射撃の処理
* @details	射撃入力がある場合は射撃
*/
void Player::HandleShooting(void)
{
	if (m_ShotPatterns.empty()) return;

	const float deltaTime = static_cast<float>(Times::DeltaTime());
	auto& timer = m_Parameters.m_ShotTimer;
	const bool isShotInput = KeyConfig::IsShot();

	// タイマー更新
	timer.m_CooldownTimer += deltaTime;

	// =========================
	// ▶ 継続射撃中
	// =========================
	if (m_IsShooting)
	{
		timer.m_DurationTimer += deltaTime;

		// 継続射撃時間内なら撃つ
		if (timer.m_DurationTimer < timer.m_DurationTime)
		{
			this->Shot();
		}
		else
		{
			// 時間が経過したら強制終了（入力があっても止める）
			m_IsShooting = false;
			timer.m_DurationTimer = 0.0f;
		}

		// 継続射撃中はここで終了
		return;
	}

	// =========================
	// ▶ 継続射撃していない時
	// =========================
	if (!isShotInput)
	{
		// 非入力中は何もしない
		return;
	}

	// --- クールダウン判定 ---
	const float adjustedCooldown = this->CalcShotCoolTime();

	// --- 新規射撃開始条件 ---
	if (!m_IsShooting && timer.m_CooldownTimer >= adjustedCooldown)
	{
		m_IsShooting = true;
		timer.m_CooldownTimer = 0.0f;
		timer.m_DurationTimer = 0.0f;
		this->Shot();

		// 演出
		ControllerManager::GetInstance().GetController(0U)->PlayVibration(SHOT_VIBRATION_INTENSITY, SHOT_VIBRATION_DURATION);
	}
}

/*
* @brief	射撃クールタイムの計算
*/
float Player::CalcShotCoolTime(void)
{
	auto& timer = m_Parameters.m_ShotTimer;
	// --- クールダウン判定 ---
	const float playerX = GetPosition().x;
	const float normalizedX = Math::Clamp((playerX + WIDTH_HALF) / (WIDTH_HALF * 2.0f), 0.0f, 1.0f);

	const float fireRateMultiplier = 0.5f + 1.5f * std::pow(normalizedX, 2.5f);

	int shotLevel = 0;
	int NowShotModeIndex = m_Parameters.m_ShotModeIndex;
	if (m_ShotPatterns[NowShotModeIndex])
		shotLevel = m_ShotPatterns[m_Parameters.m_ShotModeIndex]->GetShotLevel();

	float AttenuationRate = 0.0f;
	if (NowShotModeIndex == static_cast<int>(Actor::ShotMode::Spiral))
		AttenuationRate = cx_PlayerSpiralShot_AttenuationRate;


	const float levelMultiplier = (1.0f + DEFAULT_SHOTLEVEL_COEFFICIENT * static_cast<float>(shotLevel)) * (1.0f - AttenuationRate);
	return timer.m_CooldownTime / (fireRateMultiplier * levelMultiplier);
}



/*
* @brief	残機状態の処理
* @details	体力が0以下になった場合の処理
*/
void Player::HandleLifeState(void)
{
	// 死亡判定更新
	if (m_Parameters.m_Health.GetCurrent() <= 0.0f)
	{
		// 演出
		SceneController::GetInstance().PlayHitStop(DEAD_HITSTOP_DURATION);
		Camera::Main().GetGameObject()->PlayShake(DEAD_CAMERA_SHAKE_INTENSITY, DEAD_CAMERA_SHAKE_DURATION);
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::Explosion);
		ControllerManager::GetInstance().GetController(0U)->PlayVibration(DEATH_VIBRATION_INTENSITY, DEATH_VIBRATION_DURATION);

		// 残機がある場合は残機を減らして体力を回復
		if (m_LifeStock > 1)
		{
			--m_LifeStock;
			m_Parameters.m_IsDead = true;
			m_Parameters.m_Health.SetCurrent(m_Parameters.m_Health.GetMax());
			StartRespawn();
			SetPosition(DEFAULT_RESPAWN_POSITION);
		}
		// 残機がない場合は死亡フラグ、破棄フラグを立てる
		else
		{
			m_Parameters.m_IsDead = true;
			Destroy();
		}
	}
}



void Player::StartRespawn(void)
{
	// 初回だけ距離をセット
	auto& timer = m_Parameters.m_ShotTimer;
	if (!m_IsRespawning)
	{
		KeyConfig::canMove = false;
		m_DeadPosition = GetPosition();
		m_IsRespawning = true;
		timer.m_RespawnTimer = 0.0f;
		timer.m_ColorToggleTimer = 0.0f;
		StartUnbeatable();
	}
}



/*
* @brief	リスポーン処理
*/
void Player::Respawn(void)
{
	// それでもリスポーン中じゃないなら返す
	if (!m_IsRespawning) return;

	auto& timer = m_Parameters.m_ShotTimer;
	float deltaTime = static_cast<float>(Times::DeltaTime());

	// --- 無敵時間経過処理 ---
	timer.m_RespawnTimer += deltaTime;

	// --- リスポーン移動 ---
	const float RATE = timer.m_RespawnTimer / timer.m_RespawnTime;
	const float EASE = static_cast<float>(Ease::OutCirc(RATE));
	const Float3 LERP_POS = m_DeadPosition.lerp(DEFAULT_PLAYER_POSITION, EASE);

	// リスポーン時間中に移動
	SetPosition(LERP_POS);

	// リス座標に戻ったらリスポーン完了
	if (RATE >= 1.f)
	{
		KeyConfig::canMove = true;
		m_IsRespawning = false;
		m_Parameters.m_IsDead = false;
		StartUnbeatable();
	}
}





// ======================================================================================================================================================
// 無敵化の開始 [◆]
// ======================================================================================================================================================
void Player::StartUnbeatable()
{
	m_Parameters.m_ShotTimer.m_Unbeatabletimer = 0.f;
	m_Parameters.m_ShotTimer.m_ColorToggleTimer = 0.f;
	m_IsUnbeatable = true;
}





// ======================================================================================================================================================
// 無敵状態の更新 [◆]
// ======================================================================================================================================================
void Player::Unbeatable()
{
	if (!m_IsUnbeatable) return;

	auto& timer = m_Parameters.m_ShotTimer;
	float dt = static_cast<float>(Times::DeltaTime());
	timer.m_Unbeatabletimer += dt;
	timer.m_ColorToggleTimer += dt;



	// --- 一定間隔で色を切り替え ---
	const float blinkInterval = 0.3f; // 点滅間隔
	if (m_Parameters.m_ShotTimer.m_ColorToggleTimer >= blinkInterval)
	{
		const float ALPHA = static_cast<float>(static_cast<bool>(m_Sprite->GetColor().a) ^ true);
		ChangePlayerColor(ColorF(1.f, 1.f, 1.f, ALPHA));

		timer.m_ColorToggleTimer = 0.f;
	}

	// --- 無敵時間終了処理 ---
	if (timer.m_Unbeatabletimer - m_Parameters.m_ShotTimer.m_UnbeatableTime >= 0.0f)
	{
		timer.m_ColorToggleTimer = timer.m_Unbeatabletimer = 0.f;
		m_IsUnbeatable = false;
		ChangePlayerColor(Palette::White);
	}
}





// ======================================================================================================================================================
// 削除処理 [◆]
// ======================================================================================================================================================
void Player::Destroy()
{
	m_LS->ReleasePlayer();
	GameObject::Destroy();
}





// ======================================================================================================================================================
// 体力の更新 [◆]
// ======================================================================================================================================================
void Player::HealthBarUpdate()
{
	// 変化があればHPバーを更新
	if (std::fabs(m_Parameters.m_Health - m_OldHealth) > 0.f)
		m_HealthBar->SetFillRate(m_Parameters.m_Health.GetRate());

	// 今回の結果を保存
	m_OldHealth = m_Parameters.m_Health.GetCurrent();
}





// ======================================================================================================================================================
// スプライトの更新 [◆]
// ======================================================================================================================================================
void Player::SpriteUpdate()
{
	const float AMOUNT = static_cast<float>(IDLE_SPRITE_AMOUNT);

	// 時間の加算
	m_SpriteOffset += static_cast<float>(Times::DeltaTime()) * IDLE_SPRITE_SPEED * (m_IsCountUp ? 1.f : -1.f);

	// 上限クランプ
	if (m_SpriteOffset >= AMOUNT)
	{
		m_SpriteOffset = AMOUNT - (m_SpriteOffset - AMOUNT);	// 超過分は減らす
		m_IsCountUp = false;									// カウント方法を反転
	}

	// 下限クランプ
	else if (m_SpriteOffset < 0.f)
	{
		m_SpriteOffset = -m_SpriteOffset;						// 超過分は減らす
		m_IsCountUp = true;										// カウント方法を反転
	}



	// 更新
	const uint OFFSET = static_cast<uint>(m_SpriteOffset) % IDLE_SPRITE_AMOUNT;
	const float U = OFFSET / AMOUNT;

	const float MIN_U = U;
	const float MAX_U = U + (1.f / AMOUNT);
	const Float4 UV(MAX_U, 1.f, MIN_U, 0.f);
	m_SpriteCBuffer.Update(UV);
}





// ======================================================================================================================================================
// スプライトの情報を定数バッファへ [◆]
// ======================================================================================================================================================
void Player::SendSpriteCBuffer() const
{
	m_SpriteCBuffer.SendPS();
}
