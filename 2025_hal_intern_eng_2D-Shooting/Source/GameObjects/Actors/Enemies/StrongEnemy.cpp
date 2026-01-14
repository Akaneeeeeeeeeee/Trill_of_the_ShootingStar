#include "StrongEnemy.h"
#include "Bullet/Bullet.h"
#include "RectComponent.h"
#include "CircleCollider.h"
#include "SceneController.h"
#include "Player.h"

StrongEnemy::StrongEnemy(const String& name,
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
	: EnemyBase(name, stagecount, phasecount, movetype, modes,itemdroprate, position, rotation, scale, direction, params, bulletcolor)
{
}

StrongEnemy::~StrongEnemy()
{
}

/*
* @brief	初期化
* @details	各種パラメータの初期化,コンポーネントの追加
*/
void StrongEnemy::Init(void)
{
	AddComponent<RectComponent>(U"StrongEnemyRect", 100U, LayerGroup_Midground, TextureKey(U"Objects/Enemies/strong.png"), Palette::White);
	AddComponent<CircleCollider>(U"StrongEnemyCollider",0U,ColliderTag::Enemy);
	EnemyBase::Init();
}

/*
* @brief	更新
* @details	挙動、コンポーネントの更新
*/
void StrongEnemy::Update(void)
{
	EnemyBase::Update();
}

/*
* @brief	更新(後)
*/
void StrongEnemy::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
*/
void StrongEnemy::Draw(void) const
{
}

/*
* @brief	終了
*/
void StrongEnemy::Uninit(void)
{
	GameObject::Uninit();
}

void StrongEnemy::OnTriggerEnter(ColliderComponent* other)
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
	{
		ContactPlayer(player);
	}
}

void StrongEnemy::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void StrongEnemy::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}


void StrongEnemy::Shot(void)
{
	m_ShotPatterns[m_Parameters.m_ShotModeIndex]->Shot(this);
}


void StrongEnemy::DropItem(void)
{
	// アイテムドロップ処理
	if (m_pRandomModule->GetRandomFloat(0.0f, 1.0f, 2) <= this->m_ItemDropRate)
	{
		SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();
		currentScene->CreateGameObject<ATK_PowerUpItem>(String(this->m_Name + U"_ATK_PowerUpItem"), this->GetPosition());
	}
}

/*
* @brief	プレイヤーと接触
*/
void StrongEnemy::ContactPlayer(Player* player)
{
	if (!player->GetUnbeatable())
	{
		// プレイヤーを無敵にしてにダメージを与える
		player->SetUnbeatable(true);
		player->GetHealth()->AddCurrent(-m_Parameters.m_ATK);
	}
}
