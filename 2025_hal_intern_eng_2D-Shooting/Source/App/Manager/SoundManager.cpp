/*+===================================================================
	File: SoundManager.cpp
	Summary: サウンド管理クラス
	Author: 青木雄一郎
	Date: 2025/10/15
===================================================================+*/

// ===========================
//  include
// ===========================
#include "SoundManager.h"

void SoundManager::CreateSound(_In_ const String& In_Name, _In_ FilePathView In_FilePath, _In_ bool In_IsLoop, _In_ bool In_InStream)
{
	if (m_SoundMap.find(In_Name) != m_SoundMap.end())
		return;

	Audio* NewAudio = nullptr;
	if (In_InStream)
	{
		if (In_IsLoop)
			NewAudio = new Audio(Audio::Stream, FilePathView(In_FilePath), Loop::Yes);
		else
			NewAudio = new Audio(Audio::Stream, FilePathView(In_FilePath));
	}
	else
	{
		if (In_IsLoop)
			NewAudio = new Audio(FilePathView(In_FilePath), Loop::Yes);
		else
			NewAudio = new Audio(FilePathView(In_FilePath));
	}

	m_SoundMap.insert({ In_Name, std::move(NewAudio)});
}

void SoundManager::DestroySound(_In_ const String& In_Name)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->stop();
	delete itr->second;
	itr->second = nullptr;
	m_SoundMap.erase(itr);
}

void SoundManager::PlaySound(_In_ const String& In_Name)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->play();
}

void SoundManager::PlaySoundFade(_In_ const String& In_Name, _In_ float In_FadeTime)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->play(Duration(In_FadeTime));
}

void SoundManager::PlayOneShot(_In_ const String& In_Name)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->playOneShot();
}

void SoundManager::PauseSound(_In_ const String& In_Name)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->pause();
}

void SoundManager::PauseSoundFade(_In_ const String& In_Name, _In_ float In_FadeTime)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->pause(Duration(In_FadeTime));
}

void SoundManager::PauseAllSound()
{
	for(auto &itr : m_SoundMap)
	{
		itr.second->pause();
	}
}

void SoundManager::PauseAllSoundFade(_In_ float In_FadeTime)
{
	for(auto &itr : m_SoundMap)
	{
		itr.second->pause(Duration(In_FadeTime));
	}
}

void SoundManager::StopSound(_In_ const String& In_Name)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->stop();
}

void SoundManager::StopSoundFade(_In_ const String& In_Name, _In_ float In_FadeTime)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;
	itr->second->stop(Duration(In_FadeTime));
}

void SoundManager::StopAllSound()
{
	for (auto& itr : m_SoundMap)
	{
		itr.second->stop();
	}
}

void SoundManager::StopAllSoundFade(_In_ float In_FadeTime)
{
	for (auto& itr : m_SoundMap)
	{
		itr.second->stop(Duration(In_FadeTime));
	}
}

void SoundManager::PauseAllOneShot()
{
	for (auto& itr : m_SoundMap)
	{
		itr.second->pauseAllShots();
	}
}

void SoundManager::ResumeAllOneShot()
{
	for (auto& itr : m_SoundMap)
	{
		itr.second->resumeAllShots();
	}
}

void SoundManager::StopAllOneShot()
{
	for (auto& itr : m_SoundMap)
	{
		itr.second->stopAllShots();
	}
}

bool SoundManager::IsPlaying(_In_ const String& In_Name) const
{
	auto itr = m_SoundMap.find(In_Name);

	if (itr != m_SoundMap.end())
		return itr->second->isPlaying();

	return false;
}

bool SoundManager::IsPaused(_In_ const String& In_Name) const
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr != m_SoundMap.end())
		return itr->second->isPaused();
	return false;
}

void SoundManager::SetVolume(_In_ const String& In_Name, _In_ float In_Volume)
{
	auto itr = m_SoundMap.find(In_Name);
	if (itr == m_SoundMap.end())
		return;

	itr->second->setVolume(In_Volume);
}

void SoundManager::SetAllVolume(float In_Volume)
{
	for (auto& itr : m_SoundMap)
	{
		itr.second->setVolume(In_Volume);
	}
}

SoundManager::~SoundManager()
{
	StopAllSound();

	for (auto& itr : m_SoundMap)
	{
		delete itr.second;
		itr.second = nullptr;
	}
}
