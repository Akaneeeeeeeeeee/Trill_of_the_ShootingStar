#include "EnemyBase.h"
#include "Times.h"
#include "Camera.h"
#include "Player.h"
#include "ExplosionEffect.h"

namespace
{
	inline constexpr float cx_BulletSpeedRatePerSpeed = 1.5f; // 弾速の移動速度に対する倍率
}


EnemyBase::EnemyBase(const String& name,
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
	const ColorF& bulletcolor)
	: Actor(name, modes, position, rotation, scale, direction, params, position, bulletcolor),
	m_StageCount(stagecount), m_PhaseCount(phasecount), m_MoveType(movetype), m_pPlayer(Player::ThisIsMe()), m_ItemDropRate(itemdroprate)
{
	// 射撃モードの初期化(リストの最初の要素をセット)
	m_Parameters.m_ShotModeIndex = static_cast<int>(*modes.begin());
	m_pRandomModule = std::make_unique<RandomModule>();
};


void EnemyBase::Init(void)
{
	// 各パラメータをステージとフェーズに応じて増加させる
	AdjustParameters();
}

/*
* @brief	更新
*/
void EnemyBase::Update(void)
{
	//m_pPlayer = Player::ThisIsMe();

	if (m_pPlayer && m_pPlayer->GetIsDestroy())
	{
		m_pPlayer = nullptr;
	}

	// デルタタイム取得
	float deltatime = static_cast<float>(Times::DeltaTime());
	// 移動
	Move(deltatime);
	// 射撃
	HandleShooting();
	// 死亡判定
	HandleLifeState();
	// コンポーネントの更新
	GameObject::Update();

	// 画面外から戻ってくることがあるなら敵ごとに判定を変える必要あり
	if (this->GetPosition().x < -WIDTH_HALF - this->GetScale().x / 2 ||
		this->GetPosition().y < -HEIGHT_HALF - this->GetScale().y / 2 || this->GetPosition().y > HEIGHT_HALF + this->GetScale().y / 2)
	{
		Destroy();
	}
}

void EnemyBase::LateUpdate(void)
{
	// コンポーネントの更新(後)
	GameObject::LateUpdate();
}

/*
* @brief	移動
*/
void EnemyBase::Move(const float deltatime)
{
	const float radius = 50.0f;		// 半径大きめ
	const float period = 1.5f;		// 回転速度

	// 出現からの経過時間を更新
	auto& timer = m_Parameters.m_ShotTimer;
	timer.m_LifeTimer += deltatime;

	// 移動タイプによって処理を分岐
	switch (m_MoveType)
	{
	case MoveType::None:
		break;
	case MoveType::Linear:
		// 直線移動
		m_Direction.x = -1.0f; // x-方向に移動
		break;
	case MoveType::Zigzag:
	{
		const float freq = 0.75f; // 1秒間に何回切り替えるか（＝波の速さ）

		m_Direction.x = -1.0f;
		m_Direction.y = static_cast<float>(Math::Sign(Math::Sin(timer.m_LifeTimer * Math::Pi * freq))); // 四角波で±1に切り替える

		m_Direction = m_Direction.normalized(); // 速度一定にする
		break;
	}
	case MoveType::Circle:
	{
		// 現在の経過時間に基づいて角度を計算
		float angle = Math::TwoPiF * (Math::Fmod(timer.m_LifeTimer, period) / period);

		// 左に移動する中心位置（速度×時間で動かす）
		Vector2 center = Vector2(m_SpawnPosition.x, m_SpawnPosition.y) + Vector2(-m_Parameters.m_Speed * timer.m_LifeTimer, 0.0f);
		Vector2 offset = Vector2(Math::Cos(angle), Math::Sin(angle)) * radius;

		// 最終位置を設定
		this->SetPosition(Vector3(center + offset, 0.0f));
		return;
	}
	case MoveType::Wave:
		// 上下移動
		m_Direction.y = Math::Sin(timer.m_LifeTimer * 2.0f); // y方向にサイン波で移動
		m_Direction.x = -1.0f;					// x-方向に移動
		break;
	case MoveType::Eight:
	{
		// 現在の経過時間に基づいて角度を計算
		float t = timer.m_LifeTimer * Math::TwoPiF / period;

		// 非対称なX振幅制御
		float leftRightBias = Math::Sin(t);
		float xAmplitude = (leftRightBias < 0) ? 150.0f : 100.0f;
		float yAmplitude = 55.0f;

		// 左に進む中心座標（出現位置基準）
		Vector2 center = Vector2(m_SpawnPosition.x, m_SpawnPosition.y) + Vector2(-timer.m_LifeTimer * m_Parameters.m_Speed, 0.0f);

		// オフセットによる8の字軌道
		float x = xAmplitude * Math::Sin(t);
		float y = yAmplitude * Math::Sin(t) * Math::Cos(t);

		Vector2 offset = Vector2(x, y);

		// 最終位置を指定
		this->SetPosition(Vector3(center + offset, 0.0f));
		return;
	}
	case MoveType::Boss:
	break;
	default:
		break;
	}
	// 速度を考慮して位置を更新
	this->SetPosition(this->GetPosition() + m_Direction * m_Parameters.m_Speed * deltatime);
}

/*
* @brief	体力状態の処理
* @detail	体力が0になったらアイテムを落とす
*/
void EnemyBase::HandleLifeState(void)
{
	// 体力が0以下なら死亡フラグを立てる
	if (m_Parameters.m_Health.GetCurrent() <= 0.0f)
	{
		m_Parameters.m_IsDead = true;

		// 爆発エフェクトの生成
		SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();
		if (!currentScene->GetGameObject<ExplosionEffect>(this->GetName() + U"_ExplosionEffect"))
			currentScene->CreateGameObject<ExplosionEffect>(this->GetName() + U"_ExplosionEffect", 1.f, Point{ 3,3 }, Palette::White, GetPosition(), Vector3::Zero(), DEFAULT_EFFECT_SCALE);

		// プレイヤーに攻撃方法を付与
		this->GiveShotPattern();
		// アイテムドロップ
		this->DropItem();
		this->Destroy();
	}
}

/*
* @brief	射撃管理
*/
void EnemyBase::HandleShooting(void)
{
	if (m_ShotPatterns.empty()) return;

	// デルタタイム取得
	float deltatime = static_cast<float>(Times::DeltaTime());
	auto& timer = m_Parameters.m_ShotTimer;

	// 移動方向がゼロベクトルなら左方向に射撃
	m_ShotDirection = (m_Direction.lengthSq() <= std::numeric_limits<float>::epsilon()) ? Vector3::Left() : m_Direction;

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
				SetBulletSpeed(GetSpeed() * cx_BulletSpeedRatePerSpeed);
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
* @brief	プレイヤーに射撃パターンを付与
*/
void EnemyBase::GiveShotPattern(void)
{
	if (!m_pPlayer) return;
	auto HaveShotModeList = GetAllShotPatternData();

	for(const auto &itr : HaveShotModeList)
		m_pPlayer->AddShotPattern(itr.first);
}

/*
* @brief	パラメータの調整
* @detail	ステージとフェーズに応じてパラメータを増加させる
*/
void EnemyBase::AdjustParameters(void)
{
	// 係数を計算
	float stageFactor = 1.0f + 0.1f * (m_StageCount);		// ステージごとに10%上昇
	float phaseFactor = 1.0f + 0.05f * (m_PhaseCount - 1);	// フェーズごとに5%上昇
	float totalFactor = stageFactor * phaseFactor;

	// HP と攻撃力を上昇
	m_Parameters.m_Health.SetMax(m_Parameters.m_Health.GetMax() * totalFactor);
	m_Parameters.m_Health.SetCurrent(m_Parameters.m_Health.GetMax());

	m_Parameters.m_ATK *= totalFactor;

	// 防御力補正
	m_Parameters.m_DEF *= 1.0f + 0.03f * (m_PhaseCount - 1);

	// 攻撃クールダウンを短縮（最大で半分まで）
	m_Parameters.m_ShotTimer.m_CooldownTime *= Math::Clamp(1.0f - 0.05f * (m_PhaseCount - 1 + m_StageCount), 0.5f, 1.0f);

	// 弾の速度をわずかに上げる
	m_Parameters.m_BulletSpeed *= totalFactor;
}

void EnemyBase::Destroy(void)
{
	if (m_pPlayer) { m_pPlayer = nullptr; }
	Actor::Destroy();
}
