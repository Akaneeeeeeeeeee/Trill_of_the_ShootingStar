#include "SpiralShot.h"
#include "Bullet/Bullet.h"
#include "Actor.h"
#include "SceneController.h"
#include "Bullet/BulletPoolObj.h"

SpiralShot::SpiralShot(const ColorF& bulletcolor, const int ammo, const float spiralangle)
	: IShotPattern(bulletcolor, ammo)
	, m_SpiralAngle(spiralangle)
{
}

SpiralShot::~SpiralShot()
{
}


void SpiralShot::Shot(Actor* actor)
{
	// 弾の生成位置
	Vector3 pos = actor->GetPosition();

	SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
	Bullet* bullet = nullptr;

	// 螺旋角度のオフセット
	m_SpiralAngle += 10.0f; // フレームごとに回転
	int bulletCount = actor->GetBulletCount();

	for (int i = 0; i < m_Ammo; ++i)
	{
		// 発射方向の角度（放射状 + 回転）
		float angleDeg = static_cast<float>(m_SpiralAngle + (360.0f / m_Ammo) * i);
		float angleRad = static_cast<float>(angleDeg * (Math::Pi / 180.0f));

		// 方向ベクトル
		Vector3D<float> direction = Vector3D<float>(std::cos(angleRad), std::sin(angleRad), 0.0f);

		// 弾の名前
		String bulletName = actor->GetName() + U"_Bullet_" + ToString(bulletCount);
		// タグの設定
		Bullet::BulletTag tag;
		if(actor->GetName().contains(U"Player"))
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
			bullet->SetPosition(pos);
			bullet->SetDirection(direction);
			bullet->SetDamage(actor->GetATK());
			bullet->SetSpeed(actor->GetBulletSpeed());
			bullet->SetColor(m_BulletColor);
			bullet->SetLifeTime(DEFAULT_BULLET_LIFETIME);
			bullet->InitBulletTag(tag);
		}
		else
		{
			bullet = scene->CreateGameObject<Bullet>(bulletName, direction, actor->GetATK(), actor->GetBulletSpeed(), pos);
			bullet->SetColor(m_BulletColor);
			bullet->InitBulletTag(tag);
		}
		++bulletCount;
	}
	actor->SetBulletCount(bulletCount);
	actor->SetIsShooting(true);

	SoundManager::GetInstance().PlayOneShot(SoundName::SE::SingleShot);
}
