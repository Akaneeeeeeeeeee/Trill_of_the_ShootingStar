#include "BossEnemy.h"
#include "RectComponent.h"
#include "CircleCollider.h"
#include "Bullet/Bullet.h"
#include "BossHpBar.h"
#include "Times.h"
#include "WeakEnemy.h"
#include "NormalEnemy.h"
#include "StrongEnemy.h"
#include "Player.h"

BossEnemy::BossEnemy(const String& name,
	const int stagecount,
	const int phasecount,
	const BossEnemy::MoveType movetype,
	const std::initializer_list<ShotMode>& modes,
	const Vector3& position,
	const Vector3& rotation,
	const Vector3& scale,
	const Vector3& direction,
	const Parameters& params,
	const ColorF& bulletcolor,
	const float itemdroprate)
	: EnemyBase(name, stagecount, phasecount, EnemyBase::MoveType::Boss, modes, itemdroprate, position, rotation, scale, direction, params, bulletcolor)
	, m_CurrentPhase(Phase::Entrance), m_SummonTimer(0.0f), m_PhaseTimer(0.0f), m_SummonTime(5.0f), m_SummonCount(0), m_MovePhaseTimer(0.0f), m_MovePhaseTime(7.0f)
	, m_IsEntranced(false)
	, m_BossMoveType(movetype)
	, m_SpiralCenter(Vector3::Zero())
{
}

BossEnemy::~BossEnemy()
{
}

/*
* @brief	初期化
*/
void BossEnemy::Init(void)
{
	this->AddComponent<RectComponent>(U"BossEnemyRect", 100U, LayerGroup_Midground, TextureKey(String(ENEMY_PATH) + U"boss.png"));
	this->AddComponent<CircleCollider>(U"BossEnemyCollider", 0U,ColliderTag::Enemy);
	EnemyBase::Init();

	// 菱形ターゲット（例：画面中心基準）
	const float cx = 0.0f;
	const float cy = 0.0f;
	const float dx = WIDTH_HALF - GetScale().x / 2;
	const float dy = HEIGHT_HALF - GetScale().y / 2;

	m_DiamondPoints = {
		Vector3(cx, -dy, 0.0f), // 上真ん中
		Vector3(dx, cy, 0.0f), // 右真ん中
		Vector3(cx, dy, 0.0f), // 下真ん中
		Vector3(-dx, cy, 0.0f)  // 左真ん中
	};
	m_CurrentDiamondIndex = 0;

	// 十字ターゲット
	m_CrossPoints = {
		{ dx, cy, 0.0f },	// 右
		{ cx, cy, 0.0f },	// 中央
		{ cx, -dy, 0.0f },	// 上
		{ cx, dy, 0.0f }	// 下
	};
	m_CurrentCrossIndex = 0;

	// 螺旋の中心
	m_SpiralRadius = HEIGHT_HALF;
	m_SpiralAngle = 0.0f;
}

/*
* @brief	更新
*/
void BossEnemy::Update(void)
{
	// プレイヤー生存確認
	if (m_pPlayer && m_pPlayer->GetIsDestroy())
		m_pPlayer = nullptr;

	float deltaTime = static_cast<float>(Times::DeltaTime());

	// --- 実際の移動処理 ---
	Move(deltaTime);

	// --- 攻撃・召喚・生存判定 ---
	HandleShooting();

	m_SummonTimer += deltaTime;
	if (m_SummonTimer >= m_SummonTime)
	{
		HandleSummon();
		m_SummonTimer = 0.0f;
	}

	HandleLifeState();
	GameObject::Update();
}

/*
* @brief	更新(後)
*/
void BossEnemy::LateUpdate(void)
{
	EnemyBase::LateUpdate();
}

/*
* @brief	描画
*/
void BossEnemy::Draw(void) const
{
}

/*
* @brief	終了
*/
void BossEnemy::Uninit(void)
{
	GameObject::Uninit();
}

void BossEnemy::Destroy()
{
	EnemyBase::Destroy();
	m_pHealthBar->Destroy();
}

void BossEnemy::OnTriggerEnter(ColliderComponent* other)
{
	if (Bullet* bullet = dynamic_cast<Bullet*>(other->GetGameObject()))
	{
		// プレイヤーの弾かどうかを名前で判定
		if (bullet->GetBulletTag() == Bullet::BulletTag_Player)
		{
			// ダメージ計算
			float damage = bullet->GetDamage() - this->m_Parameters.m_DEF / 2;
			// 弾と衝突したらダメージを受ける
			this->m_Parameters.m_Health.SetCurrent(this->m_Parameters.m_Health.GetCurrent() - damage);

			m_pHealthBar->SetFillRate(m_Parameters.m_Health.GetRate());
			SoundManager::GetInstance().PlayOneShot(SoundName::SE::Hit);

			// まだ生きてたら
			if (m_Parameters.m_Health > 0.f)
				PlayShake(DAMAGE_SHAKE_INTENSITY, DAMAGE_SHAKE_DURATION);
			else
				SoundManager::GetInstance().PlayOneShot(SoundName::SE::Explosion);
		}
	}
	if (Player* player = dynamic_cast<Player*>(other->GetGameObject()))
	{
		ContactPlayer(player);
	}
}

void BossEnemy::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void BossEnemy::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}

/*
* @brief	射撃
*/
void BossEnemy::Shot(void)
{
	auto PlayerPos = m_pPlayer ? m_pPlayer->GetPosition() : Vector3::Zero();
	auto Direction = (PlayerPos - GetPosition()).normalized();
	if (Direction.x > 0.0f)
	{
		auto Scale = GetScale();
		if (Scale.x > 0.0f)
			SetScale(Vector3(-Scale.x, Scale.y, Scale.z));
		Direction = -(PlayerPos - GetPosition()).normalized();
	}
	else
	{
		auto Scale = GetScale();
		SetScale(Vector3(std::abs(Scale.x), Scale.y, Scale.z));
	}
	SetRotation(Vector3(0.0f, 0.0f, Math::Atan2(Direction.y, Direction.x) + Math::PiF));
	m_ShotPatterns[m_Parameters.m_ShotModeIndex]->Shot(this);
}

/*
* @brief	アイテムドロップ
*/
void BossEnemy::DropItem(void)
{
	// アイテムドロップ処理(ボスは確定で残機回復を落とす)
	SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();
	currentScene->CreateGameObject<LifeStock_RecoveryItem>(String(this->m_Name + U"_LifeStock_RecoveryItem"), this->GetPosition());
}

/*
* @brief	ボス専用移動
*/
void BossEnemy::Move(const float deltatime)
{

	auto time = m_Parameters.m_ShotTimer.m_LifeTimer;
	time += deltatime;
	auto pos = GetPosition();
	Vector3 target;

	// --- ターゲット位置決定 ---
	switch (m_BossMoveType)
	{
	case MoveType::Linear:
		target = Vector3(-WIDTH_HALF, 0.0f, 0.0f);
		break;

	case MoveType::Diamond:
		target = m_DiamondPoints[m_CurrentDiamondIndex];
		break;

	case MoveType::Cross:
		target = m_CrossPoints[m_CurrentCrossIndex];
		break;

	case MoveType::Spiral:
		m_SpiralAngle += m_SpiralAngularSpeed * deltatime;
		m_SpiralRadius -= m_SpiralRadiusSpeed * deltatime;

		pos.x = m_SpiralCenter.x + cosf(m_SpiralAngle) * m_SpiralRadius;
		pos.y = m_SpiralCenter.y + sinf(m_SpiralAngle) * m_SpiralRadius;

		// 中心到達判定
		if (m_SpiralRadius <= 0.0f)
		{
			pos = m_SpiralCenter;
			m_SpiralRadius = HEIGHT_HALF;
			m_BossMoveType = MoveType::Linear;
		}

		// Spiral中は方向を中心に向ける
		m_Direction = (m_SpiralCenter - pos).normalized();

		break;
	}

	// Spiral以外の通常移動ではターゲット方向を設定
	if (m_BossMoveType != MoveType::Spiral)
	{
		m_Direction = (target - pos).normalized();

		// 到達判定
		if ((target - pos).length() < 5.0f)
		{
			pos = target;

			if (m_BossMoveType == MoveType::Linear)
			{
				int nextType = static_cast<int>(m_BossMoveType) + 1;
				if (nextType >= static_cast<int>(MoveType::MAX))
					nextType = 0;
				m_BossMoveType = static_cast<MoveType>(nextType);
			}
			else if (m_BossMoveType == MoveType::Diamond)
			{
				m_CurrentDiamondIndex = (m_CurrentDiamondIndex + 1) % m_DiamondPoints.size();
				if (m_CurrentDiamondIndex == 0)
				{
					int nextType = static_cast<int>(m_BossMoveType) + 1;
					if (nextType >= static_cast<int>(MoveType::MAX))
						nextType = 0;
					m_BossMoveType = static_cast<MoveType>(nextType);
				}
			}
			else if (m_BossMoveType == MoveType::Cross)
			{
				m_CurrentCrossIndex = (m_CurrentCrossIndex + 1) % m_CrossPoints.size();
				if (m_CurrentCrossIndex == 0)
				{
					int nextType = static_cast<int>(m_BossMoveType) + 1;
					if (nextType >= static_cast<int>(MoveType::MAX))
						nextType = 0;
					m_BossMoveType = static_cast<MoveType>(nextType);
				}
			}

			ChangeShotPatternMoveType(static_cast<MoveType>(m_BossMoveType));
		}
	}


	pos += m_Direction * m_Parameters.m_Speed * deltatime;

	// 画面外に出ないように反転
	constexpr float marginX = 80.0f;
	constexpr float marginY = 60.0f;

	if (pos.x < -WIDTH_HALF + marginX || pos.x > WIDTH_HALF - marginX)
	{
		m_Direction.x *= -1.0f;
	}
	if (pos.y < -HEIGHT_HALF + marginY || pos.y > HEIGHT_HALF - marginY)
	{
		m_Direction.y *= -1.0f;
	}

	SetPosition(pos);
}

/*
* @brief	召喚
*/
void BossEnemy::HandleSummon(void)
{
	SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
	if (!scene) return;

	// 召喚数固定で上下に1体ずつ
	scene->CreateGameObject<NormalEnemy>(
					m_Name + U"_UpSummon_" + ToString(m_SummonCount),
					m_StageCount, m_PhaseCount,
					EnemyBase::MoveType::Circle,
					std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Wide },
					GetPosition() + Vector3(0.0f, -150.0f, 0.0f));
	scene->CreateGameObject<NormalEnemy>(
					m_Name + U"_LowSummon_" + ToString(m_SummonCount),
					m_StageCount, m_PhaseCount,
					EnemyBase::MoveType::Circle,
					std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Wide },
					GetPosition() + Vector3(0.0f, 150.0f, 0.0f));
}

/*
* @brief	射撃制御
*/
void BossEnemy::HandleShooting(void)
{
	if (m_ShotPatterns.empty()) return;

	// デルタタイム取得
	float deltatime = static_cast<float>(Times::DeltaTime());
	auto& timer = m_Parameters.m_ShotTimer;

	// プレイヤー方向を射撃方向に設定(死んでる場合は移動方向に射撃)
	m_ShotDirection = m_pPlayer ? (m_pPlayer->GetPosition() - this->GetPosition()).normalized() : m_Direction;

	// 継続射撃が必要な場合は射撃続行
	if (m_IsShooting)
	{
		timer.m_DurationTimer += deltatime;

		if (timer.m_DurationTimer >= timer.m_DurationTime)
		{
			m_IsShooting = false;
			timer.m_DurationTimer = 0.0f;
		}
		else
		{
			if (timer.m_CooldownTimer >= cx_ShotInterval)
			{
				this->Shot();
				timer.m_CooldownTimer = 0.0f;
			}
			else
				timer.m_CooldownTimer += deltatime;
		}
	}
	else
	{
		timer.m_CooldownTimer += deltatime;
		if (timer.m_CooldownTimer >= timer.m_CooldownTime)
		{
			m_IsShooting = true;
			timer.m_CooldownTimer = 0.0f;
		}
	}
}

/*
* @brief	プレイヤーと接触時の処理
*/
void BossEnemy::ContactPlayer(Player* player)
{
	if (!player->GetUnbeatable())
	{
		// プレイヤーを無敵にしてにダメージを与える
		player->SetUnbeatable(true);
		player->GetHealth()->AddCurrent(-m_Parameters.m_ATK);
	}
}

void BossEnemy::ChangeShotPatternMoveType(_In_ const BossEnemy::MoveType In_Movetype)
{
	switch (In_Movetype)
	{
	default:

	case MoveType::Linear:
	case MoveType::Spiral:
		if (TryChangeShotMode(ShotMode::Spiral))
		{
			m_Parameters.m_ShotTimer.m_CooldownTime = DEFAULT_SHOTCOOLTIME_BOSS;
			m_Parameters.m_ShotTimer.m_DurationTime = DEFAULT_SHOTDURATIONTIME_BOSS;
			m_Parameters.m_BulletSpeed = DEFAULT_BULLETSPEED_ENEMY;
		}
		break;

	case MoveType::Diamond:
	case MoveType::Cross:
		if (TryChangeShotMode(ShotMode::Laser))
		{
			m_Parameters.m_ShotTimer.m_CooldownTime = DEFAULT_SHOTCOOLTIME_BOSS * 0.2f;
			m_Parameters.m_ShotTimer.m_DurationTime = DEFAULT_SHOTDURATIONTIME_BOSS * 2.0f;
			m_Parameters.m_BulletSpeed = DEFAULT_BULLETSPEED_ENEMY * 2.0f;
		}
		break;
	}
}

bool BossEnemy::TryChangeShotMode(_In_ const ShotMode In_Mode)
{
	if (m_ShotPatterns[static_cast<int>(In_Mode)])
	{
		m_Parameters.m_ShotModeIndex = static_cast<int>(In_Mode);
		return true;
	}

	return false;
}
