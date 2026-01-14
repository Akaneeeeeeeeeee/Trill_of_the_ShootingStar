/*+===================================================================
	File: DebugInfo.cpp
	Summary:
	Author: 青木雄一郎
	Date: 2025/10/20
===================================================================+*/

// ===========================
//  include
// ===========================
#include "DebugInfo.h"
#include "ControllerGUI.h"
#include "SceneController.h"
#include "Config.h"
#include "EnemyBase.h"
#include "BossEnemy.h"
#include "Bullet/Bullet.h"
#include "Player.h"

// ===========================
//  静的メンバ変数定義
// ===========================
double DebugInfo::m_CollisionDetecProcessTime = 0.0;
double DebugInfo::m_DrawAllProcessTime = 0.0;

// ===========================
//  定数定義
// ===========================
namespace
{
	inline constexpr Float2 cx_AreaPos = Float2{ WIDTH_HALF, SCREEN_HEIGHT };
	inline constexpr Float2 cx_AreaSize = Float2{ WIDTH_HALF, 1080.0f - SCREEN_HEIGHT };
	inline constexpr uint32 cx_TextSize = 18;

	// デバッグ情報の表示位置
	inline constexpr Float2 cx_TextPosEnemyCount = cx_AreaPos + Float2{ 20.0f, 20.0f };
	inline constexpr Float2 cx_TextPosBulletCount = cx_TextPosEnemyCount + Float2{ 0.0f, 30.0f };
	inline constexpr Float2 cx_TextPosPlayerPos = cx_TextPosBulletCount + Float2{ 0.0f, 30.0f };
	inline constexpr Float2 cx_CollisionDetecProcessTimePos = cx_TextPosPlayerPos + Float2{ 0.0f, 30.0f };
	inline constexpr Float2 cx_DrawAllProcessTimePos = cx_CollisionDetecProcessTimePos + Float2{ 0.0f, 30.0f };
	inline constexpr Float2 cx_TextPosBossHealth = cx_DrawAllProcessTimePos + Float2{ 0.0f, 30.0f };
	inline constexpr Float2 cx_TextSpaceBossHealth = Float2{ 0.0f, 30.0f };
}


DebugInfo::DebugInfo()
	: m_DebugInfoArea(nullptr), m_Text(nullptr)
	, m_EnemyCount(0), m_BulletCount(0), m_PlayerPos(Float2::Zero())
{
	m_DebugInfoArea = new RectF(cx_AreaPos, cx_AreaSize);
	m_Text = new Font(FontMethod::MSDF, cx_TextSize, U"Assets/Fonts/GenEiKiwamiGo.ttf");
}

DebugInfo::~DebugInfo()
{
	delete m_DebugInfoArea;
	delete m_Text;
	m_DebugInfoArea = nullptr;
	m_Text = nullptr;
}

void DebugInfo::Update()
{
	auto Scene = SceneController::GetInstance().GetCurrentScene();

	if (!Scene)
		return;

	m_EnemyCount = Scene->CountGameObjectsOfType<EnemyBase>();
	m_BulletCount = Scene->CountGameObjectsOfType<Bullet>();
	auto player = Scene->GetGameObject<Player>(U"Player");
	if(player)
		m_PlayerPos = player->GetPosition2D();

	m_BossVec = Scene->FindGameObjectsOfContainsName<BossEnemy>(U"BossEnemy");

}

void DebugInfo::Draw()
{
	m_DebugInfoArea->draw(Palette::Whitesmoke);
	m_DebugInfoArea->drawFrame(2.5f, 0.0f, Palette::Black);

	(*m_Text)(U"EnemyCount: {}"_fmt(m_EnemyCount)).draw(cx_TextPosEnemyCount, Palette::Black);
	(*m_Text)(U"BulletCount: {}"_fmt(m_BulletCount)).draw(cx_TextPosBulletCount, Palette::Black);
	(*m_Text)(U"PlayerPos: ({:.1f}, {:.1f})"_fmt(m_PlayerPos.x, m_PlayerPos.y)).draw(cx_TextPosPlayerPos, Palette::Black);

	(*m_Text)(U"CollisionTime(ms/frame): {:.3f} ms"_fmt(m_CollisionDetecProcessTime * 1000.0)).draw(cx_CollisionDetecProcessTimePos, Palette::Black);
	(*m_Text)(U"DrawAllProcessTime: {:.3f} ms"_fmt(m_DrawAllProcessTime * 1000.0)).draw(cx_DrawAllProcessTimePos, Palette::Black);

	for (int i = 0; i < m_BossVec.size(); ++i)
	{
		if(m_BossVec[i] == nullptr)
			continue;

		float Health = m_BossVec[i]->GetHealth()->GetCurrent();
		(*m_Text)(U"Boss{} Health{:.1f}"_fmt(i + 1,Health)).draw(cx_TextPosBossHealth + cx_TextSpaceBossHealth * static_cast<float>(i), Palette::Black);
	}

}
