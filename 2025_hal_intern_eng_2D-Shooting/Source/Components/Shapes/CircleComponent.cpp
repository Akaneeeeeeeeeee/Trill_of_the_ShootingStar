// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 円の描画コンポーネント ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/06
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "CircleComponent.h"

#include "GameObject.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]






// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！！ [◆]
// ======================================================================================================================================================
CircleComponent::CircleComponent(SHAPE_ARG_CPP)
	: Shape(layer, group, texture, shapeColor,outlineColor, thickness)
	, m_Circle(Circle(1))
{
}





// ======================================================================================================================================================
// 描画処理 [◆]
// ======================================================================================================================================================
void CircleComponent::Draw() const
{
	// シェーダーの適用
	const ScopedCustomShader2D shader(*m_VS, *m_PS);
	const ScopedRenderStates2D sampler(m_SamplerState);

	// 座標変換
	const auto& transform = m_GameObject->GetTransform();
	const float scale = transform.GetRadius();
	const Float2 pos = transform.GetPosition2D() + m_GameObject->GetShakeValue();
	const float rot = transform.GetRotationZ();

	const Transformer2D transformer(Mat3x2::Scale(scale).rotated(rot).translated(pos));
	const ScopedRenderStates2D blend(m_BlendState);

	if (m_ShapeColor.a > 0.f)
	{
		if (m_Texture.IsValid()) m_Circle(m_Texture.Get()).draw(m_ShapeColor);
		else m_Circle.draw(m_ShapeColor);
	}

	if (m_OutlineColor.a > 0.f)
		m_Circle.drawFrame(m_Thickness, m_OutlineColor);
}
