// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ 入力周りの管理 ]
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

#include "Utility.h"
#include "Controller.h"
#include <Siv3D.hpp>

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// キーコンフィグ [◆]
// ======================================================================================================================================================
namespace KeyConfig
{
	// 定数
	inline constexpr XInputVibration VIB_CONFIRM{ 0.01f, 0.01f };	// 決定時のバイブレーションの強さ
	inline constexpr float VIB_CONFIRM_DURATION = 0.1f;				// 決定時のバイブレーションの長さ

	inline s3d::detail::XInput_impl PAD(uint i) { return ControllerManager::GetInstance().GetRaw(i); }

	// フラグ
	inline bool canShot = true;			// 攻撃可能か
	inline bool canSpecial = true;		// 特殊ボタンを押せるかどうか
	inline bool canChangeAttack = true;	// 攻撃の変更が可能か
	inline bool canPause = true;		// ポーズの開閉ができるかどうか
	inline bool canMove = true;			// 移動可能か
	inline bool canSelect = true;		// UIの選択できるかどうか
	inline bool canConfirm = true;		// ボタンの決定できるかどうか
	inline bool canCancel = true;		// キャンセルできるかどうか



	// アクションキー
	inline const s3d::Input ShotPC = KeyZ;
	inline const s3d::Input SpecialPC = KeyX;
	inline const s3d::Input ChangeAttackPC = KeyC;
	inline const s3d::Input PausePC = KeyEscape;

	inline s3d::Input ShotCS(uint i) { return PAD(i).buttonB; }
	inline s3d::Input SpecialCS(uint i) { return PAD(i).buttonY; }
	inline s3d::Input ChangeAttackCS(uint i) { return PAD(i).buttonX; }
	inline s3d::Input PauseCS(uint i) { return PAD(i).buttonStart; }

	// UIキー
	inline const s3d::Input RightPC = KeyRight;
	inline const s3d::Input LeftPC = KeyLeft;
	inline const s3d::Input UpPC = KeyUp;
	inline const s3d::Input DownPC = KeyDown;

	inline const InputGroup ConfirmPC = (KeyZ | KeyEnter);
	inline const s3d::Input CancelPC = KeyEscape;

	inline s3d::Input RightCS(uint i) { return PAD(i).buttonRight; }
	inline s3d::Input LeftCS(uint i) { return  PAD(i).buttonLeft; }
	inline s3d::Input UpCS(uint i) { return  PAD(i).buttonUp; }
	inline s3d::Input DownCS(uint i) { return  PAD(i).buttonDown; }

	inline s3d::Input ConfirmCS(uint i) { return PAD(i).buttonB; }
	inline s3d::Input CancelCS(uint i) { return PAD(i).buttonA; }





	// UI
	/**
	* @return 横軸（整数）
	* @remark -1：左, 0：入力なし, 1：右
	*/
	int GetHorizontal(uint controllerIndex = 0U);	// 選択の左右

	/**
	* @return 縦軸（整数）
	* @remark -1：下, 0：入力なし, 1：上
	*/
	int GetVertical(uint controllerIndex = 0U);	// 選択の上下



	/**
	* @return 押しているかどうか（bool）
	*/
	bool IsConfirm(uint controllerIndex = 0U);			// 決定（実行）
	bool IsPressConfirm(uint controllerIndex = 0U);		// 決定（押している間）
	bool IsCancel(uint controllerIndex = 0U);			// キャンセル

	// インゲーム
	/**
	* @return 向きと量（Float2）
	* @remark それぞれの軸は0.f ~ 1.f、デッドゾーンを設けたらその範囲は0.f
	*/
	Float2 GetMoveDirection(uint controllerIndex = 0U);			// 移動

	/**
	* @return 押しているかどうか（bool）
	*/
	bool IsShot(uint controllerIndex = 0U);				// ショット
	bool IsSpecial(uint controllerIndex = 0U);			// スペシャル
	bool IsChangeAttack(uint controllerIndex = 0U);		// 攻撃方法変更
	bool IsPause(uint controllerIndex = 0U);			// ポーズ



	// PCオンリー
	namespace PC
	{
		// UI
		int GetHorizontal();		// 選択の左右
		int GetHorizontalPress();	// 選択の左右
		int GetVertical();			// 選択の上下
		int GetVerticalPress();		// 選択の上下

		bool IsConfirm();			// 決定（実行）
		bool IsPressConfirm();		// 決定（押している間）
		bool IsCancel();			// キャンセル

		// インゲーム
		Float2 GetMoveDirection();			// 移動
		bool IsShot();				// ショット
		bool IsSpecial();			// スペシャル
		bool IsChangeAttack();		// 攻撃方法変更
		bool IsPause();				// ポーズ

		inline bool IsQuitWindow() { return KeyRControl.pressed() && KeyDelete.pressed(); }
	};

	// コントローラーオンリー
	namespace CS
	{
		// UI
		int GetHorizontal(uint controllerIndex);		// 選択の左右
		int GetHorizontalPress(uint controllerIndex);	// 選択の左右
		int GetVertical(uint controllerIndex);			// 選択の上下
		int GetVerticalPress(uint controllerIndex);		// 選択の上下

		bool IsConfirm(uint controllerIndex);			// 決定（実行）
		bool IsPressConfirm(uint controllerIndex);		// 決定（押している間）
		bool IsCancel(uint controllerIndex);			// キャンセル

		// インゲーム
		Float2 GetMoveDirection(uint controllerIndex);			// 移動
		bool IsShot(uint controllerIndex);				// ショット
		bool IsSpecial(uint controllerIndex);			// スペシャル
		bool IsChangeAttack(uint controllerIndex);		// 攻撃方法変更
		bool IsPause(uint controllerIndex);				// ポーズ

		bool IsAnyButtonDown(uint playerIndex = 0U);
		bool IsAnyButton(uint playerIndex = 0U);
		bool IsAnyButtonUp(uint playerIndex = 0U);
	}
};
