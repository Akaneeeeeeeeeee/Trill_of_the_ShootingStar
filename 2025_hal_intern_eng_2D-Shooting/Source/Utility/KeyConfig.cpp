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

#include "KeyConfig.h"
#include "SoundManager.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// 横方向の入力 [◆]
// ======================================================================================================================================================
int KeyConfig::GetHorizontal(uint controllerIndex)
{
	// 値の退避
	int pc = PC::GetHorizontal();					// pcの入力
	int cs = CS::GetHorizontal(controllerIndex);	// コントローラの入力

	if(pc || cs)
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::MoveCursor);

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? 0 : pc) + cs;
}

int KeyConfig::PC::GetHorizontal()
{
	return (canSelect ? static_cast<int>(RightPC.down()) - static_cast<int>(LeftPC.down()) : 0);
}

int KeyConfig::PC::GetHorizontalPress()
{
	return (canSelect ? static_cast<int>(RightPC.pressed()) - static_cast<int>(LeftPC.pressed()) : 0);
}

int KeyConfig::CS::GetHorizontal(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected() && canSelect
		? static_cast<int>(RightCS(controllerIndex).down()) - static_cast<int>(LeftCS(controllerIndex).down())
		: 0);
}

int KeyConfig::CS::GetHorizontalPress(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected() && canSelect
		? static_cast<int>(RightCS(controllerIndex).pressed()) - static_cast<int>(LeftCS(controllerIndex).pressed())
		: 0);
}





// ======================================================================================================================================================
// 縦方向の入力 [◆]
// ======================================================================================================================================================
int KeyConfig::GetVertical(uint controllerIndex)
{
	// 値の退避
	int pc = PC::GetVertical();					// pcの入力
	int cs = CS::GetVertical(controllerIndex);		// コントローラの入力

	if(pc || cs)
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::MoveCursor);

	// 1PならPCの入力も受け付ける
	return (canSelect ? ((controllerIndex ? 0 : pc) + cs) : 0);
}

int KeyConfig::PC::GetVertical()
{
	return (canSelect ? static_cast<int>(DownPC.down()) - static_cast<int>(UpPC.down()) : 0);
}

int KeyConfig::PC::GetVerticalPress()
{
	return (canSelect ? static_cast<int>(DownPC.pressed()) - static_cast<int>(UpPC.pressed()) : 0);
}


int KeyConfig::CS::GetVertical(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected() && canSelect
		? static_cast<int>(DownCS(controllerIndex).down()) - static_cast<int>(UpCS(controllerIndex).down())
		: 0);
}

int KeyConfig::CS::GetVerticalPress(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected() && canSelect
		? static_cast<int>(DownCS(controllerIndex).pressed()) - static_cast<int>(UpCS(controllerIndex).pressed())
		: 0);
}






// ======================================================================================================================================================
// 決定（確定） [◆]
// ======================================================================================================================================================
bool KeyConfig::IsConfirm(uint controllerIndex)
{
	// 値の退避
	const bool pc = PC::IsConfirm();				// pcの入力
	const bool cs = CS::IsConfirm(controllerIndex);	// コントローラの入力

	if(pc || cs)
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::Select);

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsConfirm()
{
	return ConfirmPC.up() && canConfirm;
}

bool KeyConfig::CS::IsConfirm(uint controllerIndex)
{
	const bool res = (PAD(controllerIndex).isConnected()
					? ConfirmCS(controllerIndex).up() && canConfirm
					: false);

	if(res)
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::Select);

	// コントローラーはちょっとバイブ
	if (res)
		ControllerManager::GetInstance().GetController(controllerIndex)->PlayVibration(VIB_CONFIRM, VIB_CONFIRM_DURATION);

	return res;
}





// ======================================================================================================================================================
// 決定（押している間） [◆]
// ======================================================================================================================================================
bool KeyConfig::IsPressConfirm(uint controllerIndex)
{
	// 値の退避
	const bool pc = PC::IsPressConfirm();					// pcの入力
	const bool cs = CS::IsPressConfirm(controllerIndex);	// コントローラの入力

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsPressConfirm()
{
	return ConfirmPC.pressed() && canConfirm;
}

bool KeyConfig::CS::IsPressConfirm(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected()
		? ConfirmCS(controllerIndex).pressed() && canConfirm
		: false);
}





// ======================================================================================================================================================
// キャンセル [◆]
// ======================================================================================================================================================
bool KeyConfig::IsCancel(uint controllerIndex)
{
	// 値の退避
	const bool pc = PC::IsCancel();					// pcの入力
	const bool cs = CS::IsCancel(controllerIndex);	// コントローラの入力

	if(pc || cs)
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::Cancel);

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsCancel()
{
	return CancelPC.up() && canCancel;
}

bool KeyConfig::CS::IsCancel(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected()
			? CancelCS(controllerIndex).up() && canCancel
			: false);
}





// ======================================================================================================================================================
// 移動 [◆]
// ======================================================================================================================================================
Float2 KeyConfig::GetMoveDirection(uint controllerIndex)
{
	// 値の退避
	Float2 pc = PC::GetMoveDirection();					// pcの入力
	Float2 cs = CS::GetMoveDirection(controllerIndex);	// コントローラの入力

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? Float2::Zero() : pc) + cs;
}

Float2 KeyConfig::PC::GetMoveDirection()
{
	float x = static_cast<float>(RightPC.pressed()) - static_cast<float>(LeftPC.pressed());
	float y = static_cast<float>(DownPC.pressed()) - static_cast<float>(UpPC.pressed());
	return (canMove ? Float2(x, y) : Float2::Zero());
}

Float2 KeyConfig::CS::GetMoveDirection(uint controllerIndex)
{
	// コントローラーの取得
	s3d::detail::XInput_impl controller =  PAD(controllerIndex);
	const Float2 stick(static_cast<float>(controller.leftThumbX), -static_cast<float>(controller.leftThumbY));			// スティック
	const Float2 dPad(CS::GetHorizontalPress(controllerIndex), CS::GetVerticalPress(controllerIndex));	// 十字キー

	return ((controller.isConnected() && canMove) ? (stick + dPad) : Float2::Zero());
}





// ======================================================================================================================================================
// 攻撃 [◆]
// ======================================================================================================================================================
bool KeyConfig::IsShot(uint controllerIndex)
{
	// 値の退避
	const bool pc = PC::IsShot();					// pcの入力
	const bool cs = CS::IsShot(controllerIndex);	// コントローラの入力

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsShot()
{
	return ShotPC.pressed() && canShot;
}

bool KeyConfig::CS::IsShot(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected()
			? ShotCS(controllerIndex).pressed() && canShot
			: false);
}





// ======================================================================================================================================================
// スペシャル [◆]
// ======================================================================================================================================================
bool KeyConfig::IsSpecial(uint controllerIndex)
{
	// 値の退避
	const bool pc = PC::IsSpecial();				// pcの入力
	const bool cs = CS::IsSpecial(controllerIndex);	// コントローラの入力

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsSpecial()
{
	return SpecialPC.pressed() && canSpecial;
}

bool KeyConfig::CS::IsSpecial(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected()
			? SpecialCS(controllerIndex).pressed() && canSpecial
			: false);
}





// ======================================================================================================================================================
// 攻撃タイプの切り替え [◆]
// ======================================================================================================================================================
bool KeyConfig::IsChangeAttack(uint controllerIndex)
{
	// 値の退避
	const bool pc = PC::IsChangeAttack();					// pcの入力
	const bool cs = CS::IsChangeAttack(controllerIndex);	// コントローラの入力

	if(pc || cs)
		SoundManager::GetInstance().PlayOneShot(SoundName::SE::ChangeShotMode);

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsChangeAttack()
{
	return ChangeAttackPC.up() && canChangeAttack;
}

bool KeyConfig::CS::IsChangeAttack(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected()
			? ChangeAttackCS(controllerIndex).up() && canChangeAttack
			: false);
}





// ======================================================================================================================================================
// ポーズ [◆]
// ======================================================================================================================================================
bool KeyConfig::IsPause(uint controllerIndex)
{
	// コントローラーの取得
	s3d::detail::XInput_impl controller =  ControllerManager::GetInstance().GetRaw(controllerIndex);

	// 値の退避
	const bool pc = PC::IsPause();					// pcの入力
	const bool cs = CS::IsPause(controllerIndex);	// コントローラの入力

	// 1PならPCの入力も受け付ける
	return (controllerIndex ? false : pc) || cs;
}

bool KeyConfig::PC::IsPause()
{
	return PausePC.up() && canPause;
}

bool KeyConfig::CS::IsPause(uint controllerIndex)
{
	return (PAD(controllerIndex).isConnected()
			? PauseCS(controllerIndex).up() && canPause
			: false);
}





// ======================================================================================================================================================
// 任意のボタントリガー [◆]
// ======================================================================================================================================================
bool  KeyConfig::CS::IsAnyButtonDown(uint playerIndex)
{
	const auto& gamepad = XInput(playerIndex);

	return gamepad.buttonA.down()
		|| gamepad.buttonB.down()
		|| gamepad.buttonX.down()
		|| gamepad.buttonY.down()
		|| gamepad.buttonLeft.down()
		|| gamepad.buttonRight.down()
		|| gamepad.buttonUp.down()
		|| gamepad.buttonDown.down()
		|| gamepad.buttonMenu.down()
		|| gamepad.buttonStart.down()
		|| gamepad.buttonBack.down()
		|| gamepad.buttonRB.down()
		|| gamepad.buttonLB.down()
		|| gamepad.buttonRThumb.down()
		|| gamepad.buttonLThumb.down();
}





// ======================================================================================================================================================
// 任意のボタンプレス [◆]
// ======================================================================================================================================================
bool KeyConfig::CS::IsAnyButton(uint playerIndex)
{
	const auto& gamepad = XInput(playerIndex);

	return gamepad.buttonA.pressed()
		|| gamepad.buttonB.pressed()
		|| gamepad.buttonX.pressed()
		|| gamepad.buttonY.pressed()
		|| gamepad.buttonLeft.pressed()
		|| gamepad.buttonRight.pressed()
		|| gamepad.buttonUp.pressed()
		|| gamepad.buttonDown.pressed()
		|| gamepad.buttonMenu.pressed()
		|| gamepad.buttonStart.pressed()
		|| gamepad.buttonBack.pressed()
		|| gamepad.buttonRB.pressed()
		|| gamepad.buttonLB.pressed()
		|| gamepad.buttonRThumb.pressed()
		|| gamepad.buttonLThumb.pressed();
}





// ======================================================================================================================================================
// 任意のボタンリリース [◆]
// ======================================================================================================================================================
bool KeyConfig::CS::IsAnyButtonUp(uint playerIndex)
{
	const auto& gamepad = XInput(playerIndex);

	return gamepad.buttonA.up()
		|| gamepad.buttonB.up()
		|| gamepad.buttonX.up()
		|| gamepad.buttonY.up()
		|| gamepad.buttonLeft.up()
		|| gamepad.buttonRight.up()
		|| gamepad.buttonUp.up()
		|| gamepad.buttonDown.up()
		|| gamepad.buttonMenu.up()
		|| gamepad.buttonStart.up()
		|| gamepad.buttonBack.up()
		|| gamepad.buttonRB.up()
		|| gamepad.buttonLB.up()
		|| gamepad.buttonRThumb.up()
		|| gamepad.buttonLThumb.up();
}
