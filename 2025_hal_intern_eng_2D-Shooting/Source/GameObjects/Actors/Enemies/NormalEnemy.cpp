#include "NormalEnemy.h"
#include "RectComponent.h"
#include "CircleCollider.h"
#include "Bullet/Bullet.h"
#include "Player.h"

NormalEnemy::NormalEnemy(const String& name,
	const int stagecount,
	const int phasecount,
	const EnemyBase::MoveType movetype,
	const std::initializer_list<ShotMode>& modes,
	const Vector3& position,
	const Vector3& rotation,
	const Vector3& scale,
	const Vector3& direction,
	const Parameters& params,
	const ColorF& bulletcolor,
	const float itemdroprate)
	: EnemyBase(name, stagecount, phasecount, movetype, modes, itemdroprate, position, rotation, scale, direction, params, bulletcolor)
{
}

NormalEnemy::~NormalEnemy()
{
}

/*
* @brief	初期化
* @details	各種パラメータの初期化,コンポーネントの追加
*/
void NormalEnemy::Init(void)
{
	this->AddComponent<RectComponent>(U"NormalEnemyRect", 100U, LayerGroup_Midground, TextureKey(U"Objects/Enemies/normal.png"), Palette::White);
	this->AddComponent<CircleCollider>(U"NormalEnemyCollider", 0U,ColliderTag::Enemy);
	EnemyBase::Init();
}

/*
* @brief	更新
* @details	挙動、コンポーネントの更新
*/
void NormalEnemy::Update(void)
{
	EnemyBase::Update();
}

/*
* @brief	更新(後)
*/
void NormalEnemy::LateUpdate(void)
{
	GameObject::LateUpdate();
}

/*
* @brief	描画
*/
void NormalEnemy::Draw(void) const
{
}

/*
* @brief	終了
* @details	コンポーネント取り外し、パラメータの解放
*/
void NormalEnemy::Uninit(void)
{
	GameObject::Uninit();
}

void NormalEnemy::OnTriggerEnter(ColliderComponent* other)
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

void NormalEnemy::OnTriggerStay(ColliderComponent* other)
{
	(void)other;
}

void NormalEnemy::OnTriggerExit(ColliderComponent* other)
{
	(void)other;
}


void NormalEnemy::Shot(void)
{
	m_ShotPatterns[m_Parameters.m_ShotModeIndex]->Shot(this);
}

void NormalEnemy::DropItem(void)
{
	// アイテムドロップ処理
	if (m_pRandomModule->GetRandomFloat(0.0f, 1.0f, 2) <= m_ItemDropRate)
	{
		SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();
		currentScene->CreateGameObject<DEF_PowerUpItem>(String(this->m_Name + U"_DEF_PowerUpItem"), this->GetPosition());
	}
}


void NormalEnemy::ContactPlayer(Player* player)
{
	// プレイヤーと接触したときの処理
	if (!player->GetUnbeatable())
	{
		// プレイヤーを無敵にしてにダメージを与える
		player->SetUnbeatable(true);
		player->GetHealth()->AddCurrent(-m_Parameters.m_ATK);
	}
}
