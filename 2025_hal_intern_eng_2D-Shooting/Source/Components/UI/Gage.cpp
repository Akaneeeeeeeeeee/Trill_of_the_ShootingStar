// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ゲージオブジェクト ]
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

#include "Gage.h"

#include "RectComponent.h"
#include "SceneController.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！ [◆]
// ======================================================================================================================================================
Gage::Gage(const String& name, const SliderFloat& slider, const Float3& position, const Float3& eulerAngles, const Float3& scale)
	: GameObject(name, position, eulerAngles, scale)
	, slider(slider)
	, m_Pivot(Pivot::Left)
	, m_CBuffer(std::make_unique<CBuffer<Float4>>(10U, Float4::Zero()))
{
	const auto SCENE = SceneController::GetInstance().GetCurrentScene();
	auto obj = SCENE->CreateGameObject<GameObject>(U"Gage Rect" + Format(gageAmount));
	m_Rect = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_UI, TextureKey::Empty());
	m_Rect->ChangeShader(U"ChangeUV");
	m_Rect->GetGameObject()->SetCallCBufferFunc([this]() { this->SendScopedCBuffer(); });

	gageAmount++;
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void Gage::Update()
{
	const auto& RECT = m_Rect->GetGameObject();
	const float RATE = slider.GetRate();
	const float X = (m_Pivot == Pivot::Left ? RATE : (m_Pivot == Pivot::Right ? -RATE : 1.f));	// ピボットによるXの重み
	const float Y = (m_Pivot == Pivot::Up ? RATE : (m_Pivot == Pivot::Down ? -RATE : 1.f));		// ピボットによるYの重み
	const Float3 ABS_WEIGHT(std::fabs(X), std::fabs(Y), 1.f);									// 絶対値の重み
	const Float3 SIGN((X >= 0.f ? 1.f : -1.f), (Y >= 0.f ? 1.f : -1.f), 1.f);					// 符号
	const Float3 SCALE = GetScale() * ABS_WEIGHT;												// ゲージの拡大率

	RECT->SetPosition(GetPosition() + (SCALE * 0.5f) * SIGN - (GetScale() * SIGN * 0.5f));
	RECT->SetScale(SCALE);
}





// ======================================================================================================================================================
// 定数バッファの送信 [◆]
// ======================================================================================================================================================
void Gage::SendScopedCBuffer() const
{
	const float MAX_U = (m_Pivot == Pivot::Left ? slider.GetRate() : 1.f);
	const float MAX_V = (m_Pivot == Pivot::Up ? slider.GetRate() : 1.f);
	const float MIN_U = (m_Pivot == Pivot::Right ? (1.f - slider.GetRate()) : 0.f);
	const float MIN_V = (m_Pivot == Pivot::Down ? (1.f - slider.GetRate()) : 0.f);
	m_CBuffer->Update(Float4(MAX_U, MAX_V, MIN_U, MIN_V));
	m_CBuffer->SendPS();
}

void Gage::Uninit()
{
	GameObject::Uninit();
}

void Gage::Destroy()
{
	GameObject::Destroy();
	m_Rect->GetGameObject()->Destroy();
}
