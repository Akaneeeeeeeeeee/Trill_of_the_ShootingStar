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

#pragma once

#include "RenderComponent.h"
#include <functional>

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// ボタンUI [◆]
// ======================================================================================================================================================
class Button : public RenderComponent
{
public:

	static constexpr const char32_t* FONT_PATH = U"Assets/Fonts/";
	static constexpr float FONT_DEFAULT_ALPHA = 0.5f;
	static constexpr ColorF FONT_GENERAL_COLOR = ColorF(0.f, 0.f, 0.f, FONT_DEFAULT_ALPHA);
	static constexpr ColorF FONT_HOVER_COLOR = ColorF(0.75f, 0.75f, 0.75f, FONT_DEFAULT_ALPHA * 1.25f);
	static constexpr ColorF FONT_PRESS_COLOR = ColorF(1.f, 1.f, 0.f, FONT_DEFAULT_ALPHA);
	static constexpr ColorF FONT_DISABLE_COLOR = ColorF(0.5f, 0.5f, 0.5f, FONT_DEFAULT_ALPHA * 0.75f);
	static constexpr Float3 DEFAULT_SIZE = Vector3D<float>(300.f, 50.f, 0.f);

	/**
	* @brief 接続向き
	*/
	enum class Side
	{
		Up,
		Down,
		Left,
		Right,
	};

	/**
	* @brief 状態の種類
	*/
	enum class State
	{
		General,	// 通常
		Hover,		// ホバー
		Press,		// プレス
		Disable,	// 無効
	};

private:

	RectF m_Rect;			// ボタンの矩形
	float m_RoundRadius;	// ボタンの角丸半径
	String m_Text;			// テキスト
	Font m_Font;			// フォント設定
	ColorF m_FontColor;		// フォント色

	State m_State;			// 現在の状態

	ColorF m_GeneralColor;	// 通常時の色
	ColorF m_HoverColor;	// ホバー時の色
	ColorF m_PressColor;	// 押下時の色
	ColorF m_DisableColor;	// 無効時の色

	bool m_IsEnable;		// 有効かどうか

	Button* m_Up;			// 上のボタン
	Button* m_Down;			// 下のボタン
	Button* m_Left;			// 左のボタン
	Button* m_Right;		// 右のボタン

	std::function<void()> m_Event;	// クリック時にトリガーされるイベント

public:

	Button(const String& text, std::function<void()> event = nullptr);

	void Awake() override;
	void Draw() const override;

	String Name() const override { return U"Button"; }

	/**
	* @brief クリックイベント発火
	*/
	inline void OnClick() { if (m_Event) m_Event(); }



	/**
	* @brief ボタンの角丸半径を取得
	* @return ボタンの角丸半径
	*/
	inline float GetRoundRadius() const { return m_RoundRadius; }

	/**
	* @brief フォント設定の取得
	* @return フォント設定
	*/
	inline const Font& GetFont() const { return m_Font; }

	/**
	* @brief フォント色の取得
	* @return フォント色
	*/
	inline const ColorF& GetFontColor() const { return m_FontColor; }

	/**
	* @brief 接続されたボタンの取得
	* @param side - 接続向き
	* @return その向きに登録された隣接ボタンのポインタ
	*/
	Button* GetBeside(Side side) const;

	/**
	* @brief 状態の比較
	* @param state - 比較する状態
	* @return 同じだったかどうか
	*/
	inline bool CompareState(State state) const { return m_State == state; }

	/**
	* @brief 状態の取得
	* @return 現在の状態
	*/
	State GetState() const { return m_State; }

	/**
	* @brief 現在の状態の色を取得
	* @return 現在の状態の色
	*/
	const ColorF& GetActivatedColor() const;

	/**
	* @brief 指定した状態の色を取得
	* @param state - 取得する色の種類
	*/
	const ColorF& GetColor(State state) const;

	/**
	* @brief 有効かどうかの取得
	* @return 有効かどうか
	*/
	inline bool IsEnable() const { return m_IsEnable; }





	/**
	* @brief 角丸半径の設定
	* @param 新しい角丸半径
	*/
	inline void SetRoundRadius(float roundRadius) { m_RoundRadius = roundRadius; }

	/**
	* @brief フォント設定の変更
	* @param font - フォント設定
	* @param fontColor - フォント色
	*/
	void SetFontStyle(const Font& font, const ColorF& fontColor);

	/**
	* @brief フォント設定の変更
	* @param font - フォント設定
	*/
	inline void SetFont(const Font& font) { m_Font = font; }

	/**
	* @brief フォント色の変更
	* @param color - フォント色
	*/
	inline void SetFontColor(const ColorF& color) { m_FontColor = color; }

	/**
	* @brief 接続するボタンを設定
	* @param button - 接続するボタン
	* @param side - 接続向き
	*/
	void SetBeside(Button* button, Side side);

	/**
	* @brief ボタンの状態を変更
	* @param state - 変更後の状態
	*/
	inline void ChangeState(State state) { m_State = state; }

	/**
	* @brief ボタンの色を変更
	* @param color - 変更後の色
	* @param state - 変更する色の種類
	*/
	void ChangeColor(const ColorF& color, State state);

	/**
	* @brief 有効化
	* @param isEnable - 有効化するかどうか
	* @remark falseで無効化
	*/
	void Enable(bool isEnable = true);

	/**
	* @brief 無効化
	* @param isDisable - 無効化するかどうか
	* @remark falseで有効化
	*/
	inline void Disable(bool isDisable = true) { Enable(!isDisable); }
};
