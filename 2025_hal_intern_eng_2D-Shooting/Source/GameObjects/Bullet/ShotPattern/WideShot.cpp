#include "WideShot.h"
#include "Bullet/Bullet.h"
#include "SceneController.h"
#include "Actor.h"
#include "Bullet/BulletPoolObj.h"


WideShot::WideShot(const ColorF& bulletcolor, const int count, const float angle)
	: IShotPattern(bulletcolor, count)
	, m_WideAngle(angle)
{
}

WideShot::~WideShot()
{
}


void WideShot::Shot(Actor* actor)
{
	// 現在のシーンを取得
	SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();

	// 弾の名前を設定
	String actorName = actor->GetName();
	// 弾の向きの設定(左向きに固定)
	Vector2	bulletDir = actor->GetShotDirection2D();
	int bulletCount = actor->GetBulletCount();
	Bullet* bullet = nullptr;

	for (int i = 0; i < m_Ammo; ++i)
	{
		// -1 → 左, 0 → 中央, 1 → 右
		int index = i - 1;

		// 弾の発射角度を計算（左右に振る）
		float angle = index * (this->m_WideAngle / 2.0f);

		// 基準方向（正面）をコピーして回転
		Vector2 dir = bulletDir.rotated(Math::ToRadians(angle)).normalized();

		// 弾の名前を設定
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
			bullet->SetPosition(actor->GetPosition());
			bullet->SetDirection(Vector3(dir, 0.0f));
			bullet->SetDamage(actor->GetATK());
			bullet->SetSpeed(actor->GetBulletSpeed());
			bullet->SetColor(m_BulletColor);
			bullet->SetLifeTime(5.0f); // 例: 5秒の寿命
			bullet->InitBulletTag(tag);
		}
		else
		{
			bullet = currentScene->CreateGameObject<Bullet>(bulletName, Vector3(dir, 0.0f), actor->GetATK(), actor->GetBulletSpeed(), actor->GetPosition());
			bullet->SetColor(m_BulletColor);
			bullet->InitBulletTag(tag);
		}
		++bulletCount;
	}
	actor->SetBulletCount(bulletCount);
	// 継続射撃はなし
	actor->SetIsShooting(false);

	SoundManager::GetInstance().PlayOneShot(SoundName::SE::SingleShot);
}
