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

#include "UIController.h"
#include "Times.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！！！！ [◆]
// ======================================================================================================================================================
UIController::UIController(const String& name, float inDuration, float outDuration, float idleDuration)
	: GameObject(name)
	, m_State(State::None)
	, m_InDuration(std::max(0.f, inDuration))
	, m_OutDuration(std::max(0.f, outDuration))
	, m_IdleDuration(idleDuration)
	, m_InTime(0.f)
	, m_OutTime(0.f)
	, m_IdleTime(0.f)
	, m_IsPlaying(false)
	, m_IsFinished(false)
{
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void UIController::Update()
{
	float dummy = -1.f;
	float* time[4] = { &dummy, &m_InTime, &m_IdleTime, &m_OutTime };
	const float duration[4] = { -1.f, m_InDuration, m_IdleDuration, m_OutDuration };
	const uint idx = static_cast<int>(m_State);

	const float NEXT_TIME = *time[idx] + static_cast<float>(Times::UnscaledDeltaTime());
	m_IsFinished = (NEXT_TIME > duration[idx]) && (duration[idx] >= 0.f);			// このフレームで終了かどうか



	// 更新
	{
		CommonUpdate();

		// すてーとましーん
		switch (m_State)
		{
		case State::In:		InUpdate();		break;	// 入場
		case State::Idle:	IdleUpdate();	break;	// 待機
		case State::Out:	OutUpdate();	break;	// 退場
		}
	}



	if (m_State == State::None) return;

	// 時間の加算
	if (duration[idx] >= 0.f)
		*time[idx] = NEXT_TIME;



	// 無限じゃない時間が終わったら次のステートへ
	if ((*time[idx] >= duration[idx]) && (duration[idx] >= 0.f))
	{
		m_State = static_cast<State>((int)m_State + 1);
		m_State = static_cast<State>((int)m_State % (int)State::Max);
		m_IsPlaying = (m_State == State::In) || (m_State == State::Out);
	}
}





// ======================================================================================================================================================
// 入場の再生 [◆]
// ======================================================================================================================================================
void UIController::PlayIn()
{
	m_InTime = 0.f;
	m_State = State::In;
	m_IsPlaying = true;
}





// ======================================================================================================================================================
// 退場の再生 [◆]
// ======================================================================================================================================================
void UIController::PlayOut()
{
	m_OutTime = 0.f;
	m_State = State::Out;
	m_IsPlaying = true;
}





// ======================================================================================================================================================
// 入場の終了 [◆]
// ======================================================================================================================================================
void UIController::StopIn()
{
	m_InTime = m_InDuration;
	m_State = State::Idle;
	m_IsPlaying = false;
}





// ======================================================================================================================================================
// 退場の終了 [◆]
// ======================================================================================================================================================
void UIController::StopOut()
{
	m_OutTime = m_OutDuration;
	m_State = State::None;
	m_IsPlaying = false;
}





// ======================================================================================================================================================
// 現在フェーズの経過時間を取得 [◆]
// ======================================================================================================================================================
float UIController::CurrentTime() const
{
	switch (m_State)
	{
	case UIController::State::In:	return m_InTime;
	case UIController::State::Idle: return m_IdleTime;
	case UIController::State::Out:	return m_OutTime;
	}

	return 0.f;
}





// ======================================================================================================================================================
// 現在のフェーズの長さを取得 [◆]
// ======================================================================================================================================================
float UIController::GetDuration() const
{
	switch (m_State)
	{
	case UIController::State::In:	return m_InDuration;
	case UIController::State::Idle: return m_IdleDuration;
	case UIController::State::Out:	return m_OutDuration;
	}

	return 0.f;
}

float UIController::GetDuration(State state) const
{
	switch (state)
	{
	case UIController::State::In:	return m_InDuration;
	case UIController::State::Idle: return m_IdleDuration;
	case UIController::State::Out:	return m_OutDuration;
	}

	return 0.f;
}





// ======================================================================================================================================================
// 現在のフェーズの進行度を取得 [◆]
// ======================================================================================================================================================
float UIController::GetRate() const
{
	switch (m_State)
	{
	case UIController::State::In:	return m_InTime / m_InDuration;
	case UIController::State::Idle: return (m_IdleDuration < 0.f ? 1.f : m_IdleTime / m_IdleDuration);
	case UIController::State::Out:	return m_OutTime / m_OutDuration;
	}

	return 1.f;
}
