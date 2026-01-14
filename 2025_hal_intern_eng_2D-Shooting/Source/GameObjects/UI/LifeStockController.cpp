// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 残機管理オブジェクト ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/21
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "LifeStockController.h"

#include "Text.h"
#include "RectComponent.h"
#include "Player.h"

#include "SceneController.h"
#include "Textures.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！ [◆]
// ======================================================================================================================================================
LifeStockController::LifeStockController(Player* player, const Float3& position, const Float3& eulerAngles, const Float3& scale)
	: GameObject(U"Life Stock Controller", position, eulerAngles, scale)
	, m_Player(player)
	, m_Icon(nullptr)
	, m_Text(nullptr)
{
	const auto SCENE = SceneController::GetInstance().GetCurrentScene();

	// アイコン
	auto obj = SCENE->CreateGameObject<GameObject>(U"Life Stock Icon", position - Float3(ICON_SIZE, 0.f, 0.f), Float3::Zero(), Float3(ICON_SIZE, ICON_SIZE, 1.f));
	m_Icon = obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_UI, Textures::Load(U"UI/Status/player_icon.png"));

	// テキスト
	obj = SCENE->CreateGameObject<GameObject>(U"Life Stock Text", position);
	m_Text = obj->AddComponent<Text>(U"Text", U"×0", Font(int32(ICON_SIZE * 0.6f), String(Text::FONT_PATH) + U"GenEiKiwamiGo.ttf"));
	m_Text->SetOutline(Palette::Black, 1.f);
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void LifeStockController::Update()
{
	if (m_Player)
		m_Text->SetText(U"×" + Format(m_Player->GetLifeStock()));

	else
		m_Text->SetText(U"×0");
}
