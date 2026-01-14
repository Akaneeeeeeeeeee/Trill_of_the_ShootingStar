#include "Laser.h"
#include "RectComponent.h"
#include "CircleCollider.h"
#include "SceneController.h"

Laser::Laser(
	const String& name,
	const Vector3& direction,
	const float damage,
	const float speed,
	const Vector3& position,
	const float length,
	const float lifetime,
	const ColorF& color)
	: Bullet(name, direction, damage, speed, position, Vector3::Zero(), Vector3::One(), lifetime),
	  m_Length(length),
	  m_ElapsedTime(0.0f),
	  m_BeamColor(color),
	m_Rect(nullptr)
{
	// ビームの見た目（長方形）
	m_Rect = AddComponent<RectComponent>(U"BeamRect", 10U, LayerGroup_Midground);
	m_Rect->ChangeColor(m_BeamColor);
}

Laser::~Laser()
{
}


void Laser::Init(void)
{
	// ビームの見た目のスケール設定
	//m_Rect->GetGameObject()->SetScale(Vector3(m_Length, 10.0f, 1.0f)); // 高さは仮設定（細長いビーム）
	//// ビームのコライダー（円形）を配置
	//const float radius = 8.0f;  // コライダーの半径
	//const float interval = 16.0f;  // 円と円の間隔
	//const int count = static_cast<int>(m_Length / interval);  // 必要な円の数
	//SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();

	//for (int i = 0; i < count; ++i)
	//{
	//	// Bulletをつなげてビームのコライダーとして作成
	//	Bullet* bullet = currentScene->CreateGameObject<Bullet>(
	//		m_Name + U"_LaserBullet_" + ToString(i), this->GetDirection(), this->GetDamage(), m_Speed,  // 速度0で固定
	//		this->GetPosition() + this->GetDirection().normalize() * (i * interval + interval / 2), // ビーム上に配置
	//		Vector3::Zero(),
	//		Vector3::One(),
	//		this->GetLifeTime());
	//	m_Bullets.push_back(bullet);
	//}

	// RectComponent による見た目設定
	m_Rect->GetGameObject()->SetScale(Vector3(m_Length, 10.0f, 1.0f));

	const float interval = 16.0f; // 少し広めにして数を減らす
	const int count = Max(1, static_cast<int>(m_Length / interval)); // 最低1つは必要

	SceneBase* currentScene = SceneController::GetInstance().GetCurrentScene();

	for (int i = 0; i < count; ++i)
	{
		Vector3 offset = GetDirection().normalized() * (i * interval + interval * 0.5f);
		Vector3 colliderPos = this->GetPosition() + offset;

		Bullet* collider = currentScene->CreateGameObject<Bullet>(
			m_Name + U"_LaserCollider_" + ToString(i),
			GetDirection(),
			GetDamage(),
			m_Speed,
			colliderPos,
			Vector3::Zero(),
			Vector3::One(),
			GetLifeTime());


		m_Bullets.push_back(collider);
	}
}


void Laser::Update(void)
{
	// 経過時間を更新
	m_ElapsedTime += static_cast<float>(Scene::DeltaTime());
	// ビームの色を徐々に変化させる（例: アルファ値を変化）
	float alpha = 0.5f + 0.5f * std::sin(m_ElapsedTime * 5.0f); // 0.0から1.0の間で変化
	m_BeamColor.a = alpha;
	m_Rect->ChangeColor(m_BeamColor);
	Bullet::Update();
}

void Laser::LateUpdate(void)
{
}

void Laser::Draw(void) const
{
}

void Laser::Uninit(void)
{
	/*for(int i = 0; i < m_Bullets.size(); ++i)
	{
		if (m_Bullets[i])
		{
			m_Bullets[i]->Uninit();
		}
	}*/
	Bullet::Uninit();
}
