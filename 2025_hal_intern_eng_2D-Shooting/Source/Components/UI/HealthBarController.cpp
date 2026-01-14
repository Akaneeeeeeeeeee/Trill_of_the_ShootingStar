// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ HPゲージ管理オブジェクト ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/15
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "HealthBarController.h"

#include "SceneController.h"
#include "Easing.h"
#include "Times.h"
#include "Actor.h"

#include "RectComponent.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！ [◆]
// ======================================================================================================================================================
HealthBarController::HealthBarController(const String& name, const Float3& position, const Float3& eulerAngles, const Float3& scale)
	: GameObject(name, position, eulerAngles, scale)
{
	const auto SCENE = SceneController::GetInstance().GetCurrentScene();

	//m_BG = AddComponent<RectComponent>(U"Rect");
	//m_Front = AddComponent<RectComponent>(U"Rect");
	m_DummyBar = SCENE->CreateGameObject<Gage>(U"HP Dummy" + name, SliderFloat(DEFAULT_HEALTH, DEFAULT_MAXHEALTH, 0.f), position, eulerAngles, scale);
	m_MainBar = SCENE->CreateGameObject<Gage>(U"HP Main" + name, SliderFloat(DEFAULT_HEALTH, DEFAULT_MAXHEALTH, 0.f), position, eulerAngles, scale);
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void HealthBarController::Update()
{
	const float mainRate = m_MainBar->slider.GetRate();				// メインゲージのどれだけ埋まってるかの百分率



	// メインバーの更新
	{
		// メインバーの差分に値が入っていれば
		if (m_MainState.substract)
		{
			const float timeRate = m_MainState.moveTime / MAIN_MOVING_TIME;		// 時間の進行度
			const float ease = static_cast<float>(Ease::OutQuint(timeRate));					// 進行度にイーズを適用

			// 開始地点から差分 * 進行度を減算
			m_MainBar->slider.SetRate(m_MainState.beginRate - m_MainState.substract * ease);

			// 進行度が100%を越えたら
			if (timeRate >= 1.f)
			{
				m_MainState.Reset();										// メインバーのステートをリセット
				m_DummyState.Start(m_DummyBar->slider.GetRate(), mainRate);	// ダミーをトリガー
			}
		}

		/* UVスクロールするならここ */
	}

	// ダミーバーの更新
	{
		// 遅延を満たした移動中なら
		if (m_DummyState.isMoving && m_DummyState.moveTime >= MOVE_DELAY)
		{
			const float timeRate = (m_DummyState.moveTime - MOVE_DELAY) / MOVING_TIME;					// 時間の完了度
			const float ease = static_cast<float>(Ease::OutQuint(timeRate));							// イージング付き進行度

			// 差分を進行度分に設定
			m_DummyBar->slider.SetRate(m_DummyState.beginRate - m_DummyState.substract * ease);

			// 進行度が100%になったら
			if (timeRate >= 1.f)
				m_DummyState.Reset();		// ステートをリセット
		}
	}

	// ステートの更新
	m_MainState.Update();
	m_DummyState.Update();
}

void HealthBarController::AnimState::Update()
{
	// 動いてないなら返す
	if (!isMoving) return;

	// 時間の加算
	moveTime += static_cast<float>(Times::DeltaTime());
}





void HealthBarController::LateUpdate()
{
	GameObject::LateUpdate();
}

void HealthBarController::Uninit()
{
	GameObject::Uninit();
}

void HealthBarController::Destroy()
{
	GameObject::Destroy();
	m_DummyBar->Destroy();
	m_MainBar->Destroy();
}

// ======================================================================================================================================================
// 満杯度を変更 [◆]
// ======================================================================================================================================================
void HealthBarController::SetFillRate(float rate)
{
	rate = std::clamp(rate, 0.f, 1.f);
	//PlayShake(500.f, 10.f);
	//m_MainBar->PlayShake(500.f, 10.f);

	m_MainState.Start(m_MainBar->slider.GetRate(), rate);
}
