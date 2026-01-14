/*+===================================================================
	File: ForeGroundObject.cpp
	Summary: 前景オブジェクト
	Author: 青木雄一郎
	Date: 2025/10/16
===================================================================+*/

// ===========================
//  include
// ===========================
#include "ForeGroundObject.h"
#include "RectComponent.h"
#include "Times.h"

// ===========================
//  定数
// ===========================
namespace
{
	constexpr uint cx_Layer = 400U;
}

ForeGroundObject::ForeGroundObject(_In_ const String& In_Name, _In_ FilePathView In_TexturePath, _In_ float In_MoveSpeed, _In_ MoveType_FG In_Type)
	:GameObject(In_Name)
	, m_Texture(TextureKey::Empty()), m_MoveSpeed(In_MoveSpeed)
{
	m_Texture = Textures::Load(String(In_TexturePath));

	switch (In_Type)
	{
	default:
	case MoveType_FG::Default:
		m_MoveProcess = std::bind(&ForeGroundObject::DefaultMoveProcess, this);
		break;
	case MoveType_FG::Custom: break;
	}
}

ForeGroundObject::ForeGroundObject(_In_ const String& In_Name, _In_ FilePathView In_TexturePath, _In_ float In_MoveSpeed, _In_ std::function<void()> In_CustomMoveFunc)
	: ForeGroundObject(In_Name, In_TexturePath, In_MoveSpeed, MoveType_FG::Custom)
{
	m_MoveProcess = In_CustomMoveFunc;
}

ForeGroundObject::~ForeGroundObject()
{
}

void ForeGroundObject::Init()
{
	const float SCALE = Random<float>(0.25f, 0.45f);
	auto RectC = AddComponent<RectComponent>(U"Rect", cx_Layer, LayerGroup_Foreground, m_Texture, ColorF(1.0f, 1.0f, 1.0f, 0.5f));
	RectC->ChangeLayer(cx_Layer);
	RectC->SetActive(true);
	SetScale(Vector3D<float>{ static_cast<float>(m_Texture.Get().width() * SCALE), static_cast<float>(m_Texture.Get().height() * SCALE), 1.0f });
}

void ForeGroundObject::Update()
{
	m_MoveProcess();

	CheckDestroy();
}

void ForeGroundObject::CheckDestroy()
{
	auto Pos = GetPosition2D();

	if(Pos.x < -WIDTH_HALF - GetRadius() ||
	   Pos.y < -HEIGHT_HALF - GetRadius() || Pos.y > HEIGHT_HALF + GetRadius())
	{
		Destroy();
	}
}

void ForeGroundObject::DefaultMoveProcess()
{
	SetPosition(GetPosition() + Vector3D<float>{ -m_MoveSpeed * Times::DeltaTime(), 0.0f, 0.0f });
}
