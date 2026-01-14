// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ HPゲージ管理オブジェクト ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/15
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "GameObject.h"
#include "Gage.h"

#include "SliderFloat.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// ゲージ [◆]
// ======================================================================================================================================================
class HealthBarController : public GameObject
{
	// アニメーションさせるためのステート
	struct AnimState
	{
		float beginRate = 0.f;		// 動きを付けるために開始位置を保存する変数
		float substract = 0.f;		// 差分退避保存用
		float moveTime = 0.f;		// 移動開始からの経過時間
		bool isMoving = false;		// 動いているかどうか

		void Start(float begin, float end)
		{
			moveTime = 0.f;				// 経過時間をリセット
			isMoving = true;			// 動いてる扱いにする
			beginRate = begin;			// 視点を設定
			substract = begin - end;	// 差分を設定
		}

		void Update();

		void Reset()
		{
			beginRate = 0.f;
			substract = 0.f;
			moveTime = 0.f;
			isMoving = false;
		}
	};



	// 定数
	static constexpr float MOVE_DELAY = 0.5f;					// ダミーが動き出すまでの遅延
	static constexpr float MOVING_TIME = 1.f;					// ダミーが移動に要する時間
	static constexpr float MAIN_MOVING_TIME = 0.5f;				// メインバーが移動に要する時間
	// static constexpr float BAR_UV_SCROLL_SPEED = 0.0025f;	// メインバーのUVスクロールスピード



	AnimState m_MainState;			// メインバーのステート
	AnimState m_DummyState;			// ダミーバーのステート

	class RectComponent* m_BG;		// HPの背景
	Gage* m_DummyBar;			// HPが減った時のバー
	Gage* m_MainBar;				// HPバー本体
	RectComponent* m_Front;			// HPの前景

public:

	HealthBarController(const String& name = U"Health Bar Controller", const Float3& position = Float3::Zero(), const Float3& eulerAngles = Float3::Zero(), const Float3& scale = Float3::One());

	void Update() override;

	inline RectComponent* GetHealthBG() const { return m_BG; }
	inline RectComponent* GetDummyRect() const { return m_DummyBar->GetRect(); }
	inline RectComponent* GetMainRect() const { return m_MainBar->GetRect(); }
	inline RectComponent* GetFront() const { return m_Front; }

	inline Gage* GetDummyBar() const { return m_DummyBar; }
	inline Gage* GetMainBar() const { return m_MainBar; }

	void LateUpdate() override;
	void Uninit() override;

	void Destroy() override;

	/**
	* @brief 満杯度の設定
	* @param rate - 新しい満杯度（0~1）
	*/
	void SetFillRate(float rate);
};
