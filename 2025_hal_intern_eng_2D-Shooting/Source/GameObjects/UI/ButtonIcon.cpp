// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ ボタンアイコン ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/24
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "ButtonIcon.h"
#include "RectComponent.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 宣言と初期化 [●]

uint ButtonIcon::buttonIconAmount = 0U;

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！ [◆]
// ======================================================================================================================================================
ButtonIcon::ButtonIcon(IconType icon, const Float3& position, const Float3& eulerAngles, const Float3& scale, LayerGroup group, uint layer)
	: GameObject(U"Button Icon " + Format(static_cast<uint>(icon)) + U"_" + Format(buttonIconAmount), position, eulerAngles, scale)
	, m_Icon(icon)
	, m_CBuffer(std::make_unique<CBuffer<Float4>>(10U, Float4::Zero()))
{
	auto rect = AddComponent<RectComponent>(U"Rect", layer, group, TextureKey(String(TEXTURE_PATH)));
	rect->ChangeShader(U"ChangeUV");

	++buttonIconAmount;
}





// ======================================================================================================================================================
// 定数バッファの送信 [◆]
// ======================================================================================================================================================
void ButtonIcon::SendScopedCBuffer() const
{
	const uint IDX = static_cast<uint>(m_Icon);

	const float U_AMOUNT = static_cast<float>(ATRAS_U_AMOUNT);
	const float V_AMOUNT = static_cast<float>(ATRAS_V_AMOUNT);
	const float U = static_cast<float>(IDX % ATRAS_U_AMOUNT);
	const float V = static_cast<float>(IDX / ATRAS_U_AMOUNT);

	const float MIN_U = U / U_AMOUNT;
	const float MIN_V = V / V_AMOUNT;
	const float MAX_U = MIN_U + (1.f / U_AMOUNT);
	const float MAX_V = MIN_V + (1.f / V_AMOUNT);

	m_CBuffer->Update(Float4(MAX_U, MAX_V, MIN_U, MIN_V));
	m_CBuffer->SendPS();
}
