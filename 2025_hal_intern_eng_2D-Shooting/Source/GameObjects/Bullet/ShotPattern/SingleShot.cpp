#include "SingleShot.h"
#include "SceneController.h"
#include "Bullet/Bullet.h"
#include "Actor.h"
#include "Bullet/BulletPoolObj.h"

SingleShot::SingleShot(const ColorF& bulletcolor, const int ammo)
	: IShotPattern(bulletcolor, ammo)
{
}

SingleShot::~SingleShot()
{
}

/*
* @brief	単発射撃
*/
void SingleShot::Shot(Actor* actor)
{
	// 弾の生成
	SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
	Vector2 pos = actor->GetPosition2D();
	Vector3 dir = actor->GetShotDirection();
	int bulletCount = actor->GetBulletCount();

	String bulletName = actor->GetName() + U"_Bullet_" + ToString(bulletCount);
	// タグの設定
	Bullet::BulletTag tag;
	if (actor->GetName().contains(U"Player"))
	{
		tag = Bullet::BulletTag_Player;
	}
	else
	{
		tag = Bullet::BulletTag_Enemy;
	}

	// 弾をプールから取得して初期化
	Bullet* bullet = m_BulletPoolObj->GetBulletFromPool();
	if (bullet)
	{
		bullet->SetPosition(actor->GetPosition());
		bullet->SetDirection(dir);
		bullet->SetDamage(actor->GetATK());
		bullet->SetSpeed(actor->GetBulletSpeed());
		bullet->SetColor(m_BulletColor);
		bullet->SetLifeTime(5.0f);
		bullet->InitBulletTag(tag);
	}
	else
	{
		bullet = scene->CreateGameObject<Bullet>(bulletName, dir, actor->GetATK(), actor->GetBulletSpeed(), actor->GetPosition());
		bullet->SetColor(m_BulletColor);
		bullet->InitBulletTag(tag);
	}

	++bulletCount;
	// ID加算
	actor->SetBulletCount(bulletCount);
	// 継続射撃はなし
	actor->SetIsShooting(false);

	SoundManager::GetInstance().PlayOneShot(SoundName::SE::SingleShot);
}
