// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ 矩形の描画コンポーネント ]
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

#include "RectComponent.h"

#include "GameObject.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！！ [◆]
// ======================================================================================================================================================
RectComponent::RectComponent(SHAPE_ARG_CPP)
	: Shape(layer, group, texture, shapeColor, outlineColor)
	, m_Rect(Rect(1, 1))
{

}





// ======================================================================================================================================================
// 描画処理 [◆]
// ======================================================================================================================================================
void RectComponent::Draw() const
{
	// シェーダーの適用
	const ScopedCustomShader2D shader(*m_VS, *m_PS);
	const ScopedRenderStates2D sampler(m_SamplerState);

	// 座標変換
	const auto& transform = m_GameObject->GetTransform();
	const Float2 scale = transform.GetScale2D();
	const Float2 pos = transform.GetPosition2D() + m_GameObject->GetShakeValue();
	const float rot = transform.GetRotationZ();

	const Transformer2D transformer(Mat3x2::Scale(scale).rotated(rot).translated(pos));
	const ScopedRenderStates2D blend(m_BlendState);
	const auto centerRect = m_Rect.movedBy(-m_Rect.size * 0.5f);

	if (m_ShapeColor.a > 0.f)
	{
		if (m_Texture.IsValid()) centerRect(m_Texture.Get()).draw(m_ShapeColor);
		else centerRect.draw(m_ShapeColor);
	}

	if (m_OutlineColor.a > 0.f)
		centerRect.drawFrame(m_Thickness, m_OutlineColor);
}
