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

#pragma once

#include "GameObject.h"
#include "DrawRenderer.h"


// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// アイコンタイプ [◆]
// ======================================================================================================================================================
enum class IconType : uint
{
	RStickLeft = 0,				// Rスティックを左へ
	RPushTop,					// Rスティック押し込み１
	RStickRight,				// Rスティックを右へ
	RStickUp,					// Rスティックを上へ
	RStickV,					// Rスティックを上下へ
	LPushSide,					// Lスティックを押し込み２
	RPushSide,					// Rスティックを押し込み２
	LStickTop,					// Lスティックアイコン
	RStickTop,					// Rスティックアイコン
	Empty,						// 空

	LStickDown = 10,			// Lスティックを下へ
	LStickH,					// Lスティックを左右へ
	LStickLeft,					// Lスティックを左へ
	LPushTop,					// Lスティック押し込み１
	LStickRight,				// Lスティックを右へ
	LStickUp,					// Lスティックを上へ
	LStickV,					// Lスティックを上下へ
	RStick,						// Rスティック
	RStickDown,					// Rスティックを下へ
	RStickH,					// Rスティックを左右

	LS1 = 20,
	LT,
	LT1,
	RB,
	RB1,
	RS,
	RS1,
	RT,
	RT1,
	LStick,						// Lスティック

	PaddleBottomRight1 = 30,	// エリートの右下パドル２
	PaddleTopLeft,				// エリートの左上パドル１
	PaddleTopLeft1,				// エリートの左上パドル２
	PaddleTopRight,				// エリートの右上パドル
	PaddleTopRight1,			// エリートの右上パドル２
	Xbox,						// Xboxアイコン
	XboxButton,					// Xboxボタン
	LB,
	LB1,
	LS,

	DPadRight2 = 40,			// 十字キーの右３
	DPadUp2,					// 十字キーの上３
	DPadV2,						// 十字キーの上下３
	DPadUp1,					// 十字キーの上２
	DPadUp,						// 十字キーの上１
	DPadV1,						// 十字キーの上下２
	DPadV,						// 十字キーの上下
	PaddleBottomLeft,			// エリートの左下パドル
	PaddleBottomLeft1,			// エリートの左下パドル２
	PaddleBottomRight,			// エリートの右下パドル

	DPadLeft1 = 50,				// 十字キーの左２
	DPadLeft,					// 十字キーの左
	DPadNone,					// 十字キー２
	DPadRight1,					// 十字キーの右２
	DPadRight,					// 十字キーの右１
	DPadNone2,					// 十字キー３
	DPadDown2,					// 十字キーの下３
	DPadH2,						// 十字キーの左右３
	DPadLeft2,					// 十字キーの左３

	X = 60,
	X1,
	Y,
	Y1,
	DPad,						// 十字キー
	DPad1,						// 十字キー３
	DPadDown1,					// 十字キーの下２
	DPadDown,					// 十字キーの下
	DPadH1,						// 十字キーの左右２
	DPadH,						// 十字キーの左右

	Menu = 70,
	Menu1,
	Share,
	Share1,
	Start,
	Start2,
	Start3,
	Start1,
	View,
	View1,

	Back3 = 80,
	Back1,
	A2,
	A3,
	B2,
	B3,
	X2,
	X3,
	Y2,
	Y3,

	Adaptive = 90,
	Xbox360Controller,			// Xbox360のコントローラー
	XboxOneController,			// Xbox Oneのコントローラー
	XboxController,				// Xboxシリーズのコントローラー
	A,
	A1,
	B,
	B1,
	Back,
	Back2
};





// ======================================================================================================================================================
// ボタンアイコン [◆]
// ======================================================================================================================================================
class ButtonIcon : public GameObject
{
	// 定数
	inline static constexpr uint ATRAS_U_AMOUNT = 10U;								// 横方向のアイコンの数
	inline static constexpr uint ATRAS_V_AMOUNT = 10U;								// 縦方向のアイコンの数
	inline static constexpr const char32_t* TEXTURE_PATH = U"UI/xbox_buttons.png";	// テクスチャパス

	static uint buttonIconAmount;

	IconType m_Icon;
	std::unique_ptr<CBuffer<Float4>> m_CBuffer;

public:

	ButtonIcon(IconType icon, const Float3& position = Float3::Zero(), const Float3& eulerAngles = Float3::Zero(), const Float3& scale = Float3::One(), LayerGroup group = LayerGroup_UI, uint layer = 100U);

	void SendScopedCBuffer() const override;
};
