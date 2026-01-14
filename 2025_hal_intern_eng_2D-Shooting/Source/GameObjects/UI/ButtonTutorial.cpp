// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ ボタンのチュートリアル ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/28
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "ButtonTutorial.h"

#include "Text.h"
#include "RectComponent.h"

#include "SceneController.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！ [◆]
// ======================================================================================================================================================
ButtonTutorial::ButtonTutorial(IconType icon, const String& description)
	: GameObject(U"Button Tutorial", RECT_POS, Float3::Zero(), RECT_SCALE)
{
	AddComponent<RectComponent>(U"Rect", BG_LAYER, LayerGroup_UI, Textures::NULL_KEY, Palette::Black.withAlpha(128));
	Set(icon, description);
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void ButtonTutorial::Update()
{
	// カーソルの原点を右へ
	float cursorPosX = WIDTH_HALF - MARGIN_SPACE;

	// 要素ごとに並べ替え
	for (const auto& elem : m_Elements)
	{
		auto& e = elem.second;
		const auto& textObj = e.text->GetGameObject();
		const float TEXT_WIDTH = static_cast<float>(e.text->GetRegion().w * 0.5f);

		// テキスト位置の変更
		Float3 textPos = textObj->GetPosition();
		textPos.x = cursorPosX -= TEXT_WIDTH + INDENT_SPACE;
		textObj->SetPosition(textPos);

		// アイコン一の変更
		Float3 iconPos = e.icon->GetPosition();
		iconPos.x = cursorPosX -= (BG_HEIGHT * 0.5f) + TEXT_WIDTH;
		e.icon->SetPosition(iconPos);

		// 余白の挿入
		cursorPosX -= MARGIN_SPACE;
	}
}





// ======================================================================================================================================================
// 要素の設定 [◆]
// ======================================================================================================================================================
void ButtonTutorial::Set(IconType icon, const String& description)
{
	const auto& SCENE = SceneController::GetInstance().GetCurrentScene();
	const Float3 ICON_SIZE = Float3(DESCRIPTION_SIZE, DESCRIPTION_SIZE, 1.f);
	const Float3 ELEMENT_POS(RECT_POS.x, RECT_POS.y, 0.f);

	const auto& obj = SCENE->CreateGameObject<GameObject>(U"Tutorial Icon" + Format(iconAmount), ELEMENT_POS, Float3::Zero(), ICON_SIZE);
	m_Elements[icon].text = obj->AddComponent<Text>(U"Text", description, Font(static_cast<int32>(DESCRIPTION_SIZE * 0.75f), U"Assets/Fonts/GenEiKiwamiGo.ttf"), BG_LAYER + 1U);
	m_Elements[icon].icon = SCENE->CreateGameObject<ButtonIcon>(icon, ELEMENT_POS, Float3::Zero(), ICON_SIZE, LayerGroup_UI, BG_LAYER + 2U);

	++iconAmount;
}





// ======================================================================================================================================================
// 要素の削除 [◆]
// ======================================================================================================================================================
void ButtonTutorial::Remove(IconType icon)
{
	m_Elements[icon].Reset();
}
