/*+===================================================================
	File: SceneStart.h
	Summary: スタートシーン
	Author: 青木雄一郎
	Date: 2025/10/03
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "SceneBase.h"

class SceneStart : public SceneBase
{
public:
	SceneStart();
	~SceneStart();
	void Init() override;
	void Update() override;
	void LateUpdate() override;
	void Draw() const override;
	void Uninit() override;

private:

	void PhaseUpdate();

	void SoundLoadProcess();
	void SoundVolumeSetUp();

	std::future<void> m_SoundLoadFuture;
};
