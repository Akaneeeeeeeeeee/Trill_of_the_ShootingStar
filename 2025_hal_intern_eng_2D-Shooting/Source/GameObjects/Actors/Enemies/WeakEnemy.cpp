#include "WeakEnemy.h"
#include "Bullet/Bullet.h"
#include "RectComponent.h"
#include "CircleCollider.h"
#include "Player.h"
#include "ExplosionEffect.h"

WeakEnemy::WeakEnemy(const String& name,
	const int stagecount,
	const int phasecount,
	const MoveType movetype,
	const std::initializer_list<ShotMode>& modes,
	const Vector3& position,
	const Vector3& rotation,
	const Vector3& scale,
	const Vector3& direction,
	const Parameters& params,
	const ColorF& bulletcolor,
	const float itemdroprate)
	: EnemyBase(name, stagecount, phasecount, movetype, modes, itemdroprate, position, rotation, scale, direction, params, bulletcolor)
	, m_IsExploded(false)
{
}

WeakEnemy::~WeakEnemy()
{
}

/*
* @brief	初期化
* @details	各種パラメータの初期化,コンポーネントの追加
*/
void WeakEnemy::Init(void)
{
	AddComponent<RectComponent>(U"WeakEnemyRect", 100U, LayerGroup_Midground, TextureKey(String(ENEMY_PATH) + U"weak.png"));
	AddComponent<CircleCollider>(U"WeakEnemyCollider", 0U, ColliderTag::Enemy);
	EnemyBase::Init();
}

/*
* @brief	更新
* @details	挙動、コンポーネントの更新
*/
void WeakEnemy::Update(void)
{
	EnemyBase::Update();
}

/*
* @brief	更新(後)
*/
void WeakEnemy::LateUpdate(void)
{
}

/*
* @brief	描画
*/
void WeakEnemy::Draw(void) const
{
}

/*
* @brief	終了
*/
void WeakEnemy::Uninit(void)
{
	GameObject::Uninit();
}

void WeakEnemy::OnTriggerEnter(ColliderComponent* other)
{
	if (Bullet* bullet = dynamic_cast<Bullet*>(other->GetGameObject()))
	{
		// プレイヤーの弾かどうかを名前で判定
		if (bullet->GetBulletTag() == Bullet::BulletTag_Player)
		{
			// ダメージ計算
			float damage = bullet->GetDamage() - this->m_Parameters.m_DEF / 2;
			// 弾と衝突したらダメージを受ける
			this->m_Parameters.m_Health -= damage;

			SoundManager::GetInstance().PlayOneShot(SoundName::SE::Hit);

			// まだ生きてたら
			if (m_Parameters.m_Health > 0.f)
				PlayShake(DAMAGE_SHAKE_INTENSITY, DAMAGE_SHAKE_DURATION);
			else
				SoundManager::GetInstance().PlayOneShot(SoundName::SE::Explosion);
		}
	}

	if (Player* player = dynamic_cast<Player*>(other->GetGameObject()))
		Bomb(player);
}

void WeakEnemy::OnTriggerStay(ColliderComponent* other)
{
	if (Player* player = dynamic_cast<Player*>(other->GetGameObject()))
		Bomb(player);
}

void WeakEnemy::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}


void WeakEnemy::Shot(void)
{
	m_ShotPatterns[m_Parameters.m_ShotModeIndex]->Shot(this);
}


void WeakEnemy::DropItem(void)
{
	// アイテムドロップ処理
	if (m_pRandomModule->GetRandomFloat(0.0f, 1.0f, 2) <= this->m_ItemDropRate)
	{
		SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();
		currentScene->CreateGameObject<HP_RecoveryItem>(String(this->m_Name + U"_HP_RecoveryItem"), this->GetPosition());
	}
}

/*
* @brief	プレイヤーと接触
*/
void WeakEnemy::ContactPlayer(Player* player)
{
	Bomb(player);
}


// ======================================================================================================================================================
// 自爆 [◆]
// ======================================================================================================================================================
void WeakEnemy::Bomb(Player* player)
{
	if (!player->GetUnbeatable() && !m_IsExploded && (player->GetHealth()->GetCurrent() > 0.f))
	{
		// 爆発エフェクトの生成
		SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();
		currentScene->CreateGameObject<ExplosionEffect>(this->GetName() + U"_ExplosionEffect", 1.f, Point{ 3,3 }, Palette::White, GetPosition(), Vector3::Zero(), DEFAULT_EFFECT_SCALE * 1.5f);

		// 演出
		SceneController::GetInstance().PlayFlash(DEAD_FLASH_DURATION);

		// プレイヤーのHPを0にする　SuicideAttack()使ってないのでもうちょっといい実装にできそう
		player->GetHealth()->SetCurrent(0.0f);

		// 自分は消える
		this->m_Parameters.m_Health.SetCurrent(0.0f);
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::Explosion);
		m_IsExploded = true;
	}
}
