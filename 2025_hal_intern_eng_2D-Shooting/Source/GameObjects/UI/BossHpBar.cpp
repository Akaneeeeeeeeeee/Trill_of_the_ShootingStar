/*+===================================================================
	File: BossHpBar.cpp
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/21
===================================================================+*/

// ===========================
//  include
// ===========================
#include "BossHpBar.h"
#include "SceneController.h"
#include "RectComponent.h"
#include "Textures.h"

// ===========================
//  定数定義
// ===========================
namespace
{
}

BossHpBar::BossHpBar(const String& name,const Float3& position,const Float3& scale,const Float3& BarPossOffset,const float BarScaleRate)
	: GameObject(name, position, Float3::Zero(), scale)
{
	auto Scene = SceneController::GetInstance().GetCurrentScene();

	m_Frame = Scene->CreateGameObject<GameObject>(U"HP BackGround", position, Float3::Zero(), scale);
	m_Frame->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_UI, Textures::Load(U"UI/Status/hp_bar_bg.png"));

	m_HealthBar = Scene->CreateGameObject<HealthBarController>(U"Boss Bar Controller", position + BarPossOffset, Float3::Zero(), scale * BarScaleRate);
	m_HealthBar->GetMainRect()->SetTexture(Textures::Load(U"UI/Status/main.png"));
	m_HealthBar->GetDummyRect()->SetTexture(Textures::Load(U"UI/Status/dummy.png"));
}

BossHpBar::~BossHpBar()
{
	m_Frame = nullptr;
	m_HealthBar = nullptr;
}

void BossHpBar::Update()
{
	GameObject::Update();
}

void BossHpBar::Uninit()
{
	GameObject::Uninit();
}

void BossHpBar::SetFillRate(_In_ float In_Rate) noexcept
{
	m_HealthBar->SetFillRate(In_Rate);
}

void BossHpBar::Destroy()
{
	GameObject::Destroy();
	m_Frame->Destroy();
	m_HealthBar->Destroy();
}


