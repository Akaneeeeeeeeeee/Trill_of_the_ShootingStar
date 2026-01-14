// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ 描画用コンポーネント ]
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

#include "Component.h"

#include "DrawRenderer.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// 描画用コンポーネント [◆]
// ======================================================================================================================================================
class RenderComponent : public Component
{
	inline static constexpr const char32_t* SHADER_PATH = U"Assets/Shaders/";

protected:

	const VertexShader* m_VS = nullptr;							// 頂点シェーダー
	const PixelShader* m_PS = nullptr;							// ピクセルシェーダー

	SamplerState m_SamplerState = SamplerState::ClampAniso;		// サンプラーステート
	BlendState m_BlendState;									// ブレンドステート

public:

	RenderComponent(const uint& layer = 0U, LayerGroup group = LayerGroup_Midground);
	virtual ~RenderComponent();

	virtual void Awake() override {}			// 初期化処理
	virtual void Start() override {}			// 開始処理
	virtual void Update() override {}			// 更新処理
	virtual void LateUpdate() override {}		// 後更新処理
	virtual void Draw() const = 0;				// 描画処理
	virtual void Exit() override { DrawRenderer::GetInstance().RemoveItem(this); }				// 終了処理

	virtual void OnDrawGizmos() const override {}	// ギズモ描画処理

	virtual String Name() const override = 0;	// 名前の取得



	/**
	* @brief 適用するシェーダーの変更
	* @param filePath - App/Assets/Shaders/○○.hlslの○○の部分
	*/
	void ChangeShader(const String& filePath);

	/**
	* @brief サンプラーステートの変更
	* @param ss - サンプラーステート
	*/
	void ChangeSamplerState(SamplerState ss) { m_SamplerState = ss; }



	/**
	* @brief ブレンドステートの変更
	* @param blendState - ブレンドステート
	*/
	void ChangeBlendState(BlendState blendState) { m_BlendState = blendState; }
};
