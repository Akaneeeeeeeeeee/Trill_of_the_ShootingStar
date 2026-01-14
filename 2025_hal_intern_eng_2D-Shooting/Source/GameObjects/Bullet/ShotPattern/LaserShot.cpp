#include "LaserShot.h"
#include "SceneController.h"
#include "Actor.h"
#include "Bullet/Laser.h"
#include "RectComponent.h"

LaserShot::LaserShot(const ColorF& bulletcolor, const int ammo, const float speedmultiplier)
	: IShotPattern(bulletcolor, ammo),
	m_LaserBulletCount(0), m_SpeedMultiplier(speedmultiplier)
{
}

LaserShot::~LaserShot()
{
}


void LaserShot::Shot(Actor* actor)
{
	// 弾のパラメータ設定
	SceneBase* scene = SceneController::GetInstance().GetCurrentScene();
	Vector3 pos = actor->GetPosition();
	Bullet* bullet = nullptr;
	// レーザーはレベルごとに長くなる
	const float bulletMultiplier = 1.0f + (m_ShotLevel - 1) * 0.025f; // レベルごとに +2.5%
	int bulletCount = static_cast<int>(actor->GetBulletCount() * bulletMultiplier);
	// 速度もレベルに応じて上げる
	const float speedMultiplier = 1.0f + (m_ShotLevel - 1) * 0.015f; // レベルごとに +1.5%
	float bulletspeed = actor->GetBulletSpeed() * speedMultiplier * m_SpeedMultiplier;	// デフォルトの速度倍率も考慮
	Vector3 direction = actor->GetShotDirection();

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
	for(int i = 0; i < m_Ammo; ++i)
	{
		// レーザーのオフセット位置調整
		bullet = m_BulletPoolObj->GetBulletFromPool();
		float centerOffset = (m_Ammo - 1) * 0.5f; // 中央基準
		float offsetAmount = 0.0f;
		if(bullet)
			offsetAmount = (i - centerOffset) * bullet->GetScale().x; // 弾間の距離（スケールから）

		// 発射方向に沿ってオフセットをかける
		Vector3 laseroffset = direction.normalized() * offsetAmount;
		Vector3 laserPos = pos + laseroffset;
		// 向きに合わせて弾を回転
		float angle = Math::Atan2(direction.y, direction.x);
		Vector3 rotation = Vector3(0.0f, 0.0f, angle);


		// 見た目用に矩形コンポーネントを追加
		if (bullet)
		{
			bullet->SetPosition(laserPos);
			bullet->SetDirection(direction);
			bullet->SetRotation(rotation);
			bullet->SetDamage(actor->GetATK());
			bullet->SetSpeed(bulletspeed);
			bullet->SetColor(m_BulletColor);
			bullet->SetLifeTime(DEFAULT_BULLET_LIFETIME);
			bullet->InitBulletTag(tag);
			bullet->AddComponent<RectComponent>(U"Rect" + m_LaserBulletCount, 10U, LayerGroup_Midground, TextureKey(), m_BulletColor);
		}
		else
		{
			// プールに空きがない場合は弾を生成
			String bulletName = actor->GetName() + U"_Laser_" + ToString(bulletCount);
			bullet = scene->CreateGameObject<Laser>(bulletName, direction, actor->GetATK(), actor->GetBulletSpeed(), pos);
			bullet->SetColor(m_BulletColor);
			bullet->InitBulletTag(tag);
		}
		++bulletCount;
	}
	actor->SetBulletCount(bulletCount);
	actor->SetIsShooting(false);

	SoundManager::GetInstance().PlayOneShot(SoundName::SE::LaserShot);
}
