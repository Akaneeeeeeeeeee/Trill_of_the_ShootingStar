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

#pragma once

#include "GameObject.h"
#include "ButtonIcon.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// ボタン説明セット [◆]
// ======================================================================================================================================================
struct ButtonDescription
{
	class Text* text;
	ButtonIcon* icon;

	inline void Reset() { text = nullptr; icon = nullptr; }
};





// ======================================================================================================================================================
// ボタンのチュートリアル [◆]
// ======================================================================================================================================================
class ButtonTutorial : public GameObject
{
	// 定数
	inline static constexpr uint BG_LAYER = 10000U;													// 最低レイヤー
	inline static constexpr float BG_HEIGHT = 40.f;													// 背景の高さ
	inline static constexpr Float3 RECT_SCALE = Float3(SCREEN_WIDTH, BG_HEIGHT, 1.f);				// 背景のサイズ
	inline static constexpr Float3 RECT_POS = Float3(0.f, HEIGHT_HALF - (BG_HEIGHT * 0.5f), 0.f);	// 背景の位置
	inline static constexpr float DESCRIPTION_SIZE = BG_HEIGHT * 0.75f;								// 説明のサイズ
	inline static constexpr float MARGIN_SPACE = 25.f;												// 説明毎の余白
	inline static constexpr float INDENT_SPACE = 5.f;												// アイコンと説明文の間の余白

	inline static uint iconAmount = 0U;

	std::unordered_map<IconType, ButtonDescription> m_Elements;

public:

	// 定数
	inline static constexpr float HEIGHT = BG_HEIGHT;

	/**
	* @brief コンストラクタ
	* @param icon - ボタンアイコン
	* @param description - ボタンの説明
	*/
	ButtonTutorial(IconType icon, const String& description);

	void Update() override;

	void Set(IconType icon, const String& description);
	void Remove(IconType icon);
};
