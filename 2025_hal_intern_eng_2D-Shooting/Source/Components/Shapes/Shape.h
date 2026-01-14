// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ 図形の基底コンポーネント ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/02
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "RenderComponent.h"
#include "Textures.h"

#include "Config.h"
#include <Siv3D.hpp>

#define SHAPE_ARG_H uint layer = 0U, LayerGroup group = LayerGroup_Midground, TextureKey texture = 0, const ColorF& shapeColor = Palette::White, const ColorF& outlineColor = COLOR_EMPTY,[[maybe_unused]] float thickness = 1.f
#define SHAPE_ARG_CPP uint layer, LayerGroup group, TextureKey texture, const ColorF& shapeColor, const ColorF& outlineColor,[[maybe_unused]] float thickness

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// 図形 [◆]
// ======================================================================================================================================================
class Shape : public RenderComponent
{
protected:

	TextureKey m_Texture;		// テクスチャ
	ColorF m_ShapeColor;	// 図形の色
	ColorF m_OutlineColor;	// 枠線の色

	float m_Thickness;		// 枠線の太さ

public:

	Shape(SHAPE_ARG_H);

	virtual void Draw() const override = 0;		// 描画処理

	virtual String Name() const override = 0;	// 名前の取得



	/**
	* @brief テクスチャの取得
	* @return テクスチャのポインタ
	*/
	TextureKey GetTexture() const { return m_Texture; }

	/**
	* @brief 図形の色を取得
	* @return 図形の色
	*/
	const ColorF& GetColor() const { return m_ShapeColor; }

	/**
	* @brief 図形の枠線の色を取得
	* @return 図形の枠線の色
	*/
	const ColorF& GetOutlineColor() const { return m_OutlineColor; }

	/**
	* @brief 図形の枠線の太さを取得
	* @return 図形の枠線の太さ
	*/
	const float& GetOutlineThickness() const { return m_Thickness; }




	/**
	* @brief テクスチャの設定
	* @param texture - テクスチャのポインタ
	*/
	void SetTexture(TextureKey texture) { m_Texture = texture; }

	/**
	* @brief 図形の色を変更
	* @param shapeColor - 変更後の色
	*/
	void ChangeColor(const ColorF& shapeColor) { m_ShapeColor = shapeColor; }

	/**
	* @brief 図形の枠線の色を変更
	* @param outlineColor - 変更後の色
	*/
	void ChangeOutlineColor(const ColorF& outlineColor) { m_OutlineColor = outlineColor; }

	/**
	* @brief 図形の枠線の太さを変更
	* @param thickness - 変更後の太さ
	*/
	void ChangeOutlineThickness(const float& thickness) { m_Thickness = thickness; }
};
