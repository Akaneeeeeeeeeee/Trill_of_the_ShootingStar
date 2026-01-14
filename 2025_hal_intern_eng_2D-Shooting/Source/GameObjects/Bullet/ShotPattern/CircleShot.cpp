#include "CircleShot.h"
#include "SceneController.h"
#include "Bullet/Bullet.h"
#include "Actor.h"
#include "Bullet/BulletPoolObj.h"

CircleShot::CircleShot(const ColorF& bulletcolor, const int ammo)
	: IShotPattern(bulletcolor, ammo)
{
}

CircleShot::~CircleShot()
{
}

void CircleShot::Shot(Actor* actor)
{
	// 円形に発射
	SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();

	float radius = actor->GetRadius();			// 弾の発射位置の半径
	Vector2 center = actor->GetPosition2D();	// 弾の発射位置の中心
	int bulletCount = actor->GetBulletCount();
	String actorName = actor->GetName();
	Bullet* bullet = nullptr;

	for (int i = 0; i < this->m_Ammo; ++i)
	{
		// 円形に配置
		float angle = (360.0f / m_Ammo) * i;	// 弾の間隔の角度
		float radian = Math::ToRadians(angle);		// 角度をラジアンに変換
		Vector2 dir = Vector2(Math::Cos(radian), Math::Sin(radian)); // 弾の向き
		Vector2 bulletPos = center + dir * radius;	// 弾の発射位置

		String bulletName = actorName + U"_Bullet_" + ToString(bulletCount);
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
		bullet = m_BulletPoolObj->GetBulletFromPool();
		if (bullet)
		{
			bullet->SetPosition(Vector3(bulletPos, 0.0f));
			bullet->SetDirection(Vector3(dir, 0.0f));
			bullet->SetDamage(actor->GetATK());
			bullet->SetSpeed(actor->GetBulletSpeed());
			bullet->SetColor(m_BulletColor);
			bullet->SetLifeTime(5.0f); // 例: 5秒の寿命
			bullet->InitBulletTag(tag);
		}
		else
		{
			bullet = currentScene->CreateGameObject<Bullet>(bulletName, Vector3(dir, 0.0f), actor->GetATK(), actor->GetBulletSpeed(), Vector3(bulletPos, 0.0f));
			bullet->SetColor(m_BulletColor);
			bullet->InitBulletTag(tag);
		}
		++bulletCount;
	}
	actor->SetBulletCount(bulletCount);
	actor->SetIsShooting(false);

	SoundManager::GetInstance().PlayOneShot(SoundName::SE::SingleShot);
}
