// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ テキスト描画コンポーネント ]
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

#pragma once

#include "RenderComponent.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// テキスト [◆]
// ======================================================================================================================================================
class Text : public RenderComponent
{
	String m_Text;			// テキスト
	Font m_Font;			// フォント設定
	ColorF m_FontColor;		// フォント色
	ColorF m_OutlineColor;	// 輪郭色
	float m_OutlineWidth;	// 輪郭の太さ

public:

	// 定数
	inline static constexpr const char32_t* FONT_PATH = U"Assets/Fonts/";



	Text(const String& text, const Font& font = Font(), uint layer = 0U, LayerGroup layerGroup = LayerGroup_UI);

	void Draw() const override;

	String Name() const { return U"Text"; }



	/**
	* @brief テキストの設定
	* @param txt - テキスト
	*/
	inline void SetText(const String& txt) { m_Text = txt; }

	/**
	* @brief フォント設定の変更
	* @oaram font - 新しいフォントデータ
	*/
	inline void SetFont(const Font& font) { m_Font = font; }

	/**
	* @brief フォント色の変更
	* @param color - 新しいフォント色
	*/
	inline void ChangeColor(const ColorF& color) { m_FontColor = color; }

	/**
	* @brief 輪郭設定
	* @param color - 輪郭の色
	* @param width - 輪郭の太さ
	*/
	void SetOutline(const ColorF& color, float width);



	/**
	* @brief テキストの表示領域の取得
	* @return テキストの表示領域
	*/
	inline RectF GetRegion() const { return m_Font(m_Text).region(); }
};
