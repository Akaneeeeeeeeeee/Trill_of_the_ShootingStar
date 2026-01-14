/*+===================================================================
	File: SoundManager.h
	Summary: サウンド管理クラス
	Author: 青木雄一郎
	Date: 2025/10/15
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "Singleton.h"
#include <Siv3D.hpp>

#undef PlaySound

// ===========================
//  サウンド名定数
// ===========================
namespace SoundName
{
	namespace BGM
	{
		const String TitleBGM = U"TitleBGM";
		const String Stage1BGM = U"Stage1BGM";
		const String Stage2BGM = U"Stage2BGM";
	}
	namespace SE
	{
		const String StageClear = U"StageClearSE";
		const String GameOver = U"GameOverSE";
		const String Select = U"SelectSE";
		const String Cancel = U"CancelSE";
		const String MoveCursor = U"MoveCursorSE";
		const String Healing = U"HealingSE";
		const String PowerUp = U"PowerUpSE";
		const String DefenseUp = U"DefenseUpSE";
		const String LifeUp = U"LifeUpSE";
		const String Hit = U"HitSE";
		const String Explosion = U"ExplosionSE";
		const String ChangeShotMode = U"ChangeShotModeSE";
		const String SingleShot = U"SingleShotSE";
		const String LaserShot = U"LaserShotSE";
	}
}


class SoundManager : public Singleton<SoundManager>
{
	friend class Singleton<SoundManager>;
public:

	void CreateSound(_In_ const String& In_Name, _In_ FilePathView In_FilePath, _In_ bool In_IsLoop = false, _In_ bool In_InStream = false);

	void DestroySound(_In_ const String& In_Name);

	void PlaySound(_In_ const String& In_Name);

	void PlaySoundFade(_In_ const String& In_Name, _In_ float In_FadeTime);

	/// @brief 重ねて再生
	/// @param In_Name サウンド名
	void PlayOneShot(_In_ const String& In_Name);

	void PauseSound(_In_ const String& In_Name);

	void PauseSoundFade(_In_ const String& In_Name, _In_ float In_FadeTime);

	void PauseAllSound();

	void PauseAllSoundFade(_In_ float In_FadeTime);

	void StopSound(_In_ const String& In_Name);

	void StopSoundFade(_In_ const String& In_Name, _In_ float In_FadeTime);

	void StopAllSound();

	void StopAllSoundFade(_In_ float In_FadeTime);

	void PauseAllOneShot();

	void ResumeAllOneShot();

	void StopAllOneShot();

	bool IsPlaying(_In_ const String& In_Name) const;

	bool IsPaused(_In_ const String& In_Name) const;

	/// @brief 指定された名前のボリュームを設定します。
	/// @param In_Name ボリュームを設定する対象の名前。
	/// @param In_Volume 設定するボリューム値(0.0f 〜 1.0f)。
	void SetVolume(_In_ const String& In_Name, _In_ float In_Volume);

	/// @brief すべてのボリュームを指定された値に設定します。
	/// @param In_Volume 設定するボリューム値(0.0f 〜 1.0f)。
	void SetAllVolume(_In_ float In_Volume);

private:
	SoundManager() = default;
	~SoundManager();

private:
	std::unordered_map<String, Audio*> m_SoundMap;
};
