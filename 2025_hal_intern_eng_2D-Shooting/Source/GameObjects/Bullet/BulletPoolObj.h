/*+===================================================================
	File: BulletPoolObj.h
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/21
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "GameObject.h"

// ===========================
//  前方宣言
// ===========================
class Bullet;

class BulletPoolObj : public GameObject
{
public:
	BulletPoolObj(const String& name = String(U"BulletPoolObj"));
	~BulletPoolObj();

	void Init() override;

	void LateUpdate() override;

	void Destroy() override;

	void Uninit() override;

	void AllUnActive();

	// 弾をプールから取得
	Bullet* GetBulletFromPool();


private:
	std::vector<Bullet*> m_BulletPool;
};
