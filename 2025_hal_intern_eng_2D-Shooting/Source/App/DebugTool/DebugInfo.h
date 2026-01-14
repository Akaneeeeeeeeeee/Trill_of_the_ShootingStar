/*+===================================================================
	File: DebugInfo.h
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/20
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================

// ===========================
//  前方宣言
// ===========================
class BossEnemy;

class DebugInfo
{
public:
	DebugInfo();
	~DebugInfo();

	void Update();

	void Draw();

	static void SetCollisionDetecProcessTime(_In_ double In_Time) { m_CollisionDetecProcessTime = In_Time; }
	static void SetDrawAllProcessTime(_In_ double In_Time) { m_DrawAllProcessTime = In_Time; }

private:
	RectF* m_DebugInfoArea;
	Font* m_Text;
	int m_EnemyCount;
	int m_BulletCount;
	Float2 m_PlayerPos;
	std::vector<BossEnemy*> m_BossVec;

	static double m_CollisionDetecProcessTime;
	static double m_DrawAllProcessTime;
};
