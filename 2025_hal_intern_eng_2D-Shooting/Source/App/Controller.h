// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ コントローラーの管理 ]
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

#include <Siv3D.hpp>
#include "Utility.h"

#include "Singleton.h"

#include <algorithm>

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// バイブレーション [◆]
// ======================================================================================================================================================
class Vibration
{
	const s3d::detail::XInput_impl* m_Controller;
	XInputVibration m_Motor;			// バイブレーションの強さ

	float m_Time = 0.f;		// 振動してからの経過時間
	float m_Duration = 0.f;	// 振動させる時間

	bool m_IsPlaying = false;			// 振動しているか

public:

	Vibration(const s3d::detail::XInput_impl* controller);

	void Update();

	/**
	* @brief バイブレーションの再生
	* @param motor - バイブレーションの強さ (0.0f ～ 1.0f)
	* @param duration - バイブレーションの時間 (秒)
	*/
	void Play(XInputVibration motor, float duration);
	void Play(float motor, float duration);

	/**
	* @brief バイブレーションの停止
	*/
	inline void Stop();

	inline const bool& IsPlaying() const { return m_IsPlaying; }

private:

	void Reset();
};





// ======================================================================================================================================================
// コントローラー [◆]
// ======================================================================================================================================================
class Controller
{
	// 情報
	s3d::detail::XInput_impl m_Body;	// コントローラー
	uint m_Index = 0U;						// コントローラーのインデックス
	std::unique_ptr<Vibration> m_Vibration;	// バイブレーション

	// 状態
	bool m_IsConnected = false;				// 接続されているか

public:

	Controller(uint index);

	void Update();

	/**
	* @brief XInputに紐づけられたコントローラーの生データを取得
	* @return コントローラーの生データ
	*/
	s3d::detail::XInput_impl GetBody() { return m_Body = XInput(m_Index); }



	/**
	* @brief コントローラーのバイブレーション再生
	* @param motor - バイブレーションの強さ (0.0f ～ 1.0f)
	* @param duration - バイブレーションの時間 (秒)
	*/
	void PlayVibration(XInputVibration motor, float duration);
	void PlayVibration(float motor, float duration);

	/**
	* @brief コントローラーのバイブレーション停止
	*/
	void StopVibration() { m_Vibration->Stop(); }
};





// ======================================================================================================================================================
// コントローラー管理 [◆]
// ======================================================================================================================================================
class ControllerManager : public Singleton<ControllerManager>
{
	std::unordered_map<uint, std::unique_ptr<Controller>> m_Controllers;	// コントローラーたち

public:

	void Update();

	/**
	* @brief 管理下に置くコントローラーの追加
	* @param index - コントローラーのインデックス
	*/
	void AddController(uint index);

	/**
	* @brief コントローラーの取得
	* @param index - コントローラーのインデックス
	* @return コントローラーのポインタ
	*/
	Controller* GetController(uint index);

	/**
	* @brief コントローラーの生データ取得
	* @param index - コントローラーのインデックス
	* @return コントローラーの生データ
	*/
	s3d::detail::XInput_impl GetRaw(uint index);

private:

	ControllerManager();
	~ControllerManager() override {}

	friend class Singleton<ControllerManager>;
};
