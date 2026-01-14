// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ UI管理オブジェクトのインターフェース ]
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

#include "GameObject.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// UIの人 [◆]
// ======================================================================================================================================================
class UIController : public GameObject
{
public:

	enum class State
	{
		None = 0,	// 非表示
		In,			// 入場
		Idle,		// 待機
		Out,		// 退場

		Max
	};

protected:

	State m_State;

private:

	float m_InDuration;		// 入場の長さ
	float m_OutDuration;	// 退場の長さ
	float m_IdleDuration;	// 待機の長さ

	float m_InTime;			// 入場の時間
	float m_OutTime;		// 退場の時間
	float m_IdleTime;		// 待機の時間

	bool m_IsPlaying;		// 再生中かどうか
	bool m_IsFinished;		// フレーム内でフェーズ終了が確定した場合に使うやつ

public:

	/**
	* @brief コンストラクタ
	* @param inDuration - 入場の長さ
	* @param outDuration - 退場の長さ
	* @param idleDuration - 待機の長さ（負の数で無限）
	*/
	UIController(const String& name, float inDuration, float outDuration, float idleDuration = -1.f);
	virtual ~UIController() override {}

	void Update() override;		// 更新

	void PlayIn();				// 入場の再生
	void PlayOut();				// 退場の再生

	void StopIn();				// 入場の終了
	void StopOut();				// 入場の終了



	/**
	* @brief 何かしら再生中かどうかの取得
	* @return 何かしら再生中かどうか
	*/
	bool IsPlaying() const { return m_IsPlaying; }

	/**
	* @brief そのフレームでフェーズ終了するかどうかの取得
	* @return そのフレームでフェーズ終了するかどうか
	*/
	bool IsFinished() const { return m_IsFinished; }

protected:

	virtual void CommonUpdate() {}	// 全フェーズ共通する更新
	virtual void InUpdate() = 0;	// 入場時の更新
	virtual void IdleUpdate() {}	// 待機時の更新
	virtual void OutUpdate() = 0;	// 退場時の更新



	/**
	* @brief 現在のフェーズでの経過時間を取得
	* @return 現在のフェーズでの経過時間
	*/
	float CurrentTime() const;

	/**
	* @brief 現在のフェーズの長さを取得
	* @return 現在のフェーズの長さ
	*/
	float GetDuration() const;
	float GetDuration(State state) const;

	/**
	* @brief 現在のフェーズの進行度を取得
	* @return 現在のフェーズの進行度（0.f ~ 1.f）
	*/
	float GetRate() const;
};
