/*+===================================================================
	File: ForeGroundObject.h
	Summary: 前景オブジェクト
	Author: 青木雄一郎
	Date: 2025/10/16
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "GameObject.h"
#include "Textures.h"

// ===========================
//  列挙型
// ===========================
enum class MoveType_FG
{
	Default,	// デフォルト移動
	Custom,		// カスタム移動
};;

class ForeGroundObject : public GameObject
{
public:
	ForeGroundObject(_In_ const String& In_Name, _In_ FilePathView In_TexturePath, _In_ float In_MoveSpeed,_In_ MoveType_FG In_Type);
	ForeGroundObject(_In_ const String& In_Name, _In_ FilePathView In_TexturePath, _In_ float In_MoveSpeed, _In_ std::function<void()> In_CustomMoveFunc);
	~ForeGroundObject();
	void Init() override;
	void Update() override;

private:

	void CheckDestroy();

	void DefaultMoveProcess();

private:

	TextureKey m_Texture;
	float m_MoveSpeed;

	std::function<void()> m_MoveProcess;
};
