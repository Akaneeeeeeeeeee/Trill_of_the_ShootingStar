#include "SceneTest.h"
#include "GameManager.h"

#include "GameOverController.h"
#include "Player.h"
#include "WeakEnemy.h"
#include "NormalEnemy.h"
#include "StrongEnemy.h"
#include "BossEnemy.h"
#include "GameClearController.h"
#include "StageBG.h"
#include "SoundManager.h"
#include "HealthBarController.h"
#include "RectComponent.h"
#include "ForeGroundSpawner.h"
#include "Bullet/ShotPattern/SpiralShot.h"
#include "Text.h"
#include "Textures.h"
#include "Obstacles/Obstacle.h"

namespace
{
	GameClearController* g_obj;
	HealthBarController* healthBar;
	ForeGroundSpawner* g_FgSpawner;

	float hp = 1.f;
}

SceneTest::SceneTest()
{
}

SceneTest::~SceneTest()
{
}

void SceneTest::Init()
{
	GameManager::GetInstance().ChangeGameState(GameState::Start);

	//g_FgSpawner = CreateGameObject<ForeGroundSpawner>(U"ForeGroundSpawner", Vector3D<float>(SCREEN_WIDTH * 0.6f, 0.0f, 0.0f));
	//g_FgSpawner->SetSpawnInterval(3.0f);
	//g_FgSpawner->SetSpawnEnabled(true);
	CreateGameObject<StageBG>();

	const Float3 HP_SCALE(600.f, 100.f, 0.f);
	const Float3 HP_POS(Float3(WIDTH_HALF - (HP_SCALE.x * 0.5f), -HEIGHT_HALF + (HP_SCALE.y * 0.5f), 0.f));
	auto obj = CreateGameObject<GameObject>(U"HP BackGround", HP_POS, Float3::Zero(), HP_SCALE);
	obj->AddComponent<RectComponent>(U"Rect", 0U, LayerGroup_UI, Textures::Load(U"UI/Status/hp_bar_bg.png"));
	healthBar = CreateGameObject<HealthBarController>(U"Boss Bar Controller", HP_POS + Float3(-21.5f, 0.f, 0.f), Float3::Zero(), HP_SCALE * 0.845f);
	healthBar->GetMainRect()->SetTexture(Textures::Load(U"UI/Status/main.png"));
	healthBar->GetDummyRect()->SetTexture(Textures::Load(U"/UI/Status/dummy.png"));

	SoundManager::GetInstance().CreateSound(U"bgm_stage1", U"Assets/Sound/2_23_AM.mp3", true, true);
	SoundManager::GetInstance().PlaySound(U"bgm_stage1");

	this->CreateGameObject<Player>(String(U"Player"), std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Single }, Vector3D<float>(-200.0f, 0.0f, 0.0f));
	//this->CreateGameObject<Player>(String(U"Player"), DEFAULT_PLAYER_SHOTMODE, Vector3D<float>(-200.0f, 0.0f, 0.0f));
	//this->CreateGameObject<WeakEnemy>(String(U"testWeakEnemy"), MoveType::UpDown, Vector3D<float>(-100.0f, 0.0f, 0.0f));
	//this->CreateGameObject<NormalEnemy>(String(U"testNormalEnemy"), MoveType::UpDown, Vector3D<float>(0.0f, 0.0f, 0.0f));
	//this->CreateGameObject<StrongEnemy>(String(U"testStrongEnemy"), MoveType::UpDown, Vector3D<float>(100.0f, 0.0f, 0.0f));
	this->CreateGameObject<BossEnemy>(String(U"BossEnemy"), 3, 3, BossEnemy::MoveType::Linear, std::initializer_list<Actor::ShotMode>{ Actor::ShotMode::Single }, Vector3D<float>(200.0f, 0.0f, 0.0f));
	//this->CreateGameObject<Obstacle>(String(U"testObstacle"));
	//this->CreateGameObject<Obstacle>(String(U"testObstacle1"), MoveType::Linear, DEFAULT_ENEMY_SPEED, DEFAULT_ENEMY_ATK, Vector3(200.0f, 0.0f, 0.0f), Vector3(30.0f, 30.0f, 0.0f));
	SetBackColor(Palette::Coral);
	g_obj = CreateGameObject<GameClearController>();
}

void SceneTest::Uninit()
{

}

void SceneTest::Update()
{
	if (KeyEnter.down())
		SceneController::GetInstance().PlayHitStop(1.f);

	if (KeyW.down() || KeyS.down())
		healthBar->SetFillRate(std::clamp(hp += (static_cast<float>(KeyW.down() - KeyS.down()) * 0.1f), 0.f, 1.f));

	// ゲーム開始演出中とフェーズチェンジ中は無敵
	auto ptr = GetGameObject<Player>(U"Player");
	if (ptr)
		ptr->SetUnbeatable(!GameManager::GetInstance().GetIsInGame());

	if ((XInput(0).buttonRThumb.down() || KeyP.down()) && !g_obj->IsPlaying())
		g_obj->PlayIn();
}

void SceneTest::LateUpdate()
{

}

void SceneTest::Draw() const
{

}
