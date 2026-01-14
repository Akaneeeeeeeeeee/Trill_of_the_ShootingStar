// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ボタンUI ]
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

#include "Button.h"

#include "GameObject.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！ [◆]
// ======================================================================================================================================================
Button::Button(const String& text, std::function<void()> event)
	: RenderComponent(1000U, LayerGroup_UI)
	, m_Rect(Rect(1))
	, m_RoundRadius(0.f)
	, m_Text(text)
	, m_FontColor(Palette::White)
	, m_Event(std::move(event))
	, m_State(State::General)
	, m_GeneralColor(FONT_GENERAL_COLOR)
	, m_HoverColor(FONT_HOVER_COLOR)
	, m_PressColor(FONT_PRESS_COLOR)
	, m_DisableColor(FONT_DISABLE_COLOR)
	, m_IsEnable(true)
	, m_Up(nullptr)
	, m_Down(nullptr)
	, m_Left(nullptr)
	, m_Right(nullptr)
{
}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void Button::Awake()
{
	const auto& transform = m_GameObject->GetTransform();
	const Float2 scale = transform.GetScale2D();

	String path = (std::u32string(FONT_PATH) + U"irohamaru-Light.ttf");
	Font font(static_cast<int32>(scale.y * 0.5f), path, FontStyle::Default);
	m_RoundRadius = scale.y * 0.5f;

	// 初期フォント設定
	SetFontStyle(font, m_FontColor);
}





// ======================================================================================================================================================
// 描画処理 [◆]
// ======================================================================================================================================================
void Button::Draw() const
{
	const auto& transform = m_GameObject->GetTransform();
	const Float2 scale = transform.GetScale2D();
	const Float2 pos = transform.GetPosition2D();
	const float rot = transform.GetRotationZ();

	// 座標返還
	const Transformer2D transformer(Mat3x2::Rotate(rot).translated(pos));
	const auto center = m_Rect.movedBy(-m_Rect.size * 0.5f).scaled(scale);	// 倍率は最後に
	const RoundRect rect(center, m_RoundRadius);

	// 描画処理
	rect.draw(GetActivatedColor());
	rect.drawFrame(1.f, Palette::Dimgray);
	m_Font(m_Text).drawAt(m_Font.fontSize(), m_Rect.center(), m_FontColor);
}





// ======================================================================================================================================================
// ボタンの取得 [◆]
// ======================================================================================================================================================
Button* Button::GetBeside(Side side) const
{
	switch (side)
	{
	case Button::Side::Up:	  return m_Up;
	case Button::Side::Down:  return m_Down;
	case Button::Side::Left:  return m_Left;
	case Button::Side::Right: return m_Right;
	}

	return nullptr;
}





// ======================================================================================================================================================
// 現在の状態の色を取得 [◆]
// ======================================================================================================================================================
const ColorF& Button::GetActivatedColor() const
{
	switch (m_State)
	{
	case Button::State::General: return m_GeneralColor;
	case Button::State::Hover:	 return m_HoverColor;
	case Button::State::Press:	 return m_PressColor;
	case Button::State::Disable: return m_DisableColor;
	}

	return COLOR_EMPTY;
}





// ======================================================================================================================================================
// 指定した状態の色を取得 [◆]
// ======================================================================================================================================================
const ColorF& Button::GetColor(State state) const
{
	switch (state)
	{
	case Button::State::General: return m_GeneralColor;
	case Button::State::Hover:	 return m_HoverColor;
	case Button::State::Press:	 return m_PressColor;
	case Button::State::Disable: return m_DisableColor;
	}

	return COLOR_EMPTY;
}





// ======================================================================================================================================================
// フォント設定の変更 [◆]
// ======================================================================================================================================================
void Button::SetFontStyle(const Font& font, const ColorF& fontColor)
{
	m_Font = font;
	m_FontColor = fontColor;
}





// ======================================================================================================================================================
// 接続するボタンを設定 [◆]
// ======================================================================================================================================================
void Button::SetBeside(Button* button, Side side)
{
	switch (side)
	{
	case Button::Side::Up:	  m_Up	  = button;	break;
	case Button::Side::Down:  m_Down  = button;	break;
	case Button::Side::Left:  m_Left  = button;	break;
	case Button::Side::Right: m_Right = button;	break;
	}
}





// ======================================================================================================================================================
// タイプ別色変更 [◆]
// ======================================================================================================================================================
void Button::ChangeColor(const ColorF& color, State state)
{
	switch (state)
	{
	case Button::State::General: m_GeneralColor = color; break;
	case Button::State::Hover:	 m_HoverColor = color;	 break;
	case Button::State::Press:	 m_PressColor = color;	 break;
	case Button::State::Disable: m_DisableColor = color; break;
	}
}





// ======================================================================================================================================================
// 有効化 [◆]
// ======================================================================================================================================================
void Button::Enable(bool isEnable)
{
	m_IsEnable = isEnable;
	m_State = (isEnable ? m_State : State::Disable);
}
