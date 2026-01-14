// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ゲームループ管理 ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/02
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "Game.h"
#include "GameManager.h"
#include "SceneController.h"
#include "DrawRenderer.h"
#include "Controller.h"
#include "SceneStart.h"
#include "SceneTitle.h"
#include "SceneStage1.h"
#include "SceneStage2.h"
#include "SceneTest.h"

#include "ControllerGUI.h"
#include "KeyConfig.h"
#include "DebugTool/Console.h"
#include "Volume.h"
#include "Times.h"
#include "DebugTool/DebugInfo.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 宣言と初期化 [●]

namespace
{
	std::unique_ptr<RenderTexture> sceneView;
	std::unique_ptr<RenderTexture> controllerGUI;

	std::unique_ptr<Font> font;

	// ポストプロセス周り
	std::unique_ptr<const PixelShader> postProcessPS;
	std::unique_ptr<const PixelShader> luminancePS;
	std::unique_ptr<const PixelShader> gaussianHorizontalPS;
	std::unique_ptr<const PixelShader> gaussianVerticalPS;

	// ブルーム
	std::unique_ptr<const RenderTexture> luminance;
	std::unique_ptr<const RenderTexture> gaussianH;
	std::unique_ptr<const RenderTexture> gaussianV;

	bool g_GizmoVisible = false;

#ifdef _DEBUG
	// ログ表示用
	static constexpr Float2 LOG_BUTTON_SIZE = Float2(50.f, 20.f);
	static constexpr Float2 LOG_POSITION = Float2(0.f, SCREEN_HEIGHT);
	static constexpr Float2 LOG_SIZE = Float2(WIDTH_HALF, 1080.f - SCREEN_HEIGHT);
	RectF LogRect(LOG_POSITION + Float2(LOG_SIZE.x - LOG_BUTTON_SIZE.x, 0.f), LOG_BUTTON_SIZE);

	// ゲーム状態のデバッグ用
	std::shared_ptr<Font> DebugFont;
	inline constexpr Float2 cx_GameDebugButtonSize = Float2(200.0f, 50.0f);
	inline constexpr Float2 cx_GameDebugButtonPos = Float2(SCREEN_HEIGHT - (cx_GameDebugButtonSize.x / 2.0f), SCREEN_HEIGHT);
	inline constexpr Float2 GameDebugButtonAreaSize = Float2(SCREEN_WIDTH - cx_GameDebugButtonSize.x, 1080.0f - SCREEN_HEIGHT);
	RectF GameClearButtonRect(cx_GameDebugButtonPos + Float2(GameDebugButtonAreaSize.x, 0.0f), cx_GameDebugButtonSize);
	RectF GameOverButtonRect(cx_GameDebugButtonPos + Float2(GameDebugButtonAreaSize.x, cx_GameDebugButtonSize.y), cx_GameDebugButtonSize);
	RectF ChangeTitleButtonRect(cx_GameDebugButtonPos + Float2(GameDebugButtonAreaSize.x, cx_GameDebugButtonSize.y * 2.0f), cx_GameDebugButtonSize);
	RectF NextStageButtonRect(cx_GameDebugButtonPos + Float2(GameDebugButtonAreaSize.x, cx_GameDebugButtonSize.y * 3.0f), cx_GameDebugButtonSize);
	RectF PrevStageButtonRect(cx_GameDebugButtonPos + Float2(GameDebugButtonAreaSize.x, cx_GameDebugButtonSize.y * 4.0f), cx_GameDebugButtonSize);
	RectF ChangeViewGizmoButtonRect(cx_GameDebugButtonPos + Float2(GameDebugButtonAreaSize.x, cx_GameDebugButtonSize.y * 5.0f), cx_GameDebugButtonSize);

	// ゲーム内情報のデバッグ表示
	DebugInfo *g_GameDebugInfo;
#endif
}

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void Game::Init()
{
	const uint32 X_SIZE = static_cast<uint32>(SCREEN_WIDTH);
	const uint32 Y_SIZE = static_cast<uint32>(SCREEN_HEIGHT);
	const Size S_SCREEN_SIZE(X_SIZE, Y_SIZE);

	sceneView = std::make_unique<RenderTexture>(S_SCREEN_SIZE);
	controllerGUI = std::make_unique<RenderTexture>(static_cast<uint32>(1920) - X_SIZE, Y_SIZE);

	// ポストプロセス
	const String SHADER_PATH = U"Assets/Shaders/PostProcess/";
	postProcessPS = std::make_unique<PixelShader>(HLSL(SHADER_PATH + U"PostProcess.hlsl", U"PS"));
	luminancePS = std::make_unique<PixelShader>(HLSL(SHADER_PATH + U"Luminance.hlsl", U"PS"));
	gaussianHorizontalPS = std::make_unique<PixelShader>(HLSL(SHADER_PATH + U"GaussianH.hlsl", U"PS"));
	gaussianVerticalPS = std::make_unique<PixelShader>(HLSL(SHADER_PATH + U"GaussianV.hlsl", U"PS"));

	if (postProcessPS->isEmpty()) throw Error();
	if (luminancePS->isEmpty()) throw Error();
	if (gaussianHorizontalPS->isEmpty()) throw Error();
	if (gaussianVerticalPS->isEmpty()) throw Error();

	// ブルーム
	luminance = std::make_unique<RenderTexture>(S_SCREEN_SIZE);
	gaussianH = std::make_unique<RenderTexture>(S_SCREEN_SIZE);
	gaussianV = std::make_unique<RenderTexture>(S_SCREEN_SIZE);


#ifdef _DEBUG
	font = std::make_unique<Font>(FontMethod::MSDF, static_cast<uint32>(LOG_BUTTON_SIZE.y * 0.5f), U"Assets/Fonts/GenEiKiwamiGo.ttf");
	DebugFont = std::make_shared<Font>(FontMethod::MSDF, static_cast<uint32>(cx_GameDebugButtonSize.y * 0.5f), U"Assets/Fonts/GenEiKiwamiGo.ttf");
	g_GizmoVisible = true;
	Window::Resize(DisplayResolution::FHD_1920x1080);
#else
	Window::Resize(DisplayResolution::HD_1280x720);
#endif
	Scene::Resize(DisplayResolution::HD_1280x720);
	Scene::SetBackground(Palette::Gray);
	Graphics::SetVSyncEnabled(true);
	Window::SetTitle(U"流星のトリル");
	System::SetTerminationTriggers(UserAction::CloseButtonClicked);	// ウィンドウを閉じるユーザアクションのみを終了操作に設定する

	DrawRenderer::GetInstance().Init();
	SceneController::GetInstance().FirstLoad<SceneStart>();
	#ifdef _DEBUG
	g_GameDebugInfo = new DebugInfo();
#endif
}





// ======================================================================================================================================================
// 更新処理 [◆]
// ======================================================================================================================================================
void Game::Update()
{
	if (KeyO.down())
		SceneController::GetInstance().PlayFlash(1.f);

#ifdef _DEBUG
	// 終了コマンド
	if (KeyConfig::PC::IsQuitWindow())
		System::Exit();

	UpdateStateDebug();
	g_GameDebugInfo->Update();
#endif

	// コントローラーの更新
	ControllerManager::GetInstance().Update();

	// シーンの更新
	SceneController::GetInstance().Update();

	// 定期更新処理
	if (Times::FixedUpdate())
	{

	}
	auto& Scene = SceneController::GetInstance();
	Scene.ExecGetAsyncCreateTasks();	// 非同期で作成中のゲームオブジェクトのタスクが完了するまで待機
}





// ======================================================================================================================================================
// 描画処理 [◆]
// ======================================================================================================================================================
void Game::Draw()
{
	DrawScene();

#ifdef _DEBUG
	DrawControllerGUI();
	DrawConsoleLog();
	DrawStateDebugButton();
	g_GameDebugInfo->Draw();
#endif
}





// ======================================================================================================================================================
// 終了処理 [◆]
// ======================================================================================================================================================
void Game::Exit()
{
#ifdef _DEBUG
	delete g_GameDebugInfo;
	g_GameDebugInfo = nullptr;
#endif
	SceneController::GetInstance().Uninit();
	Textures::Exit();
	SingletonController::ReleaseAll();
}





// ======================================================================================================================================================
// シーン描画 [◆]
// ======================================================================================================================================================
void Game::DrawScene()
{
	// シーンコントローラーへの参照を取得
	auto& Scene = SceneController::GetInstance();
	const ColorF BG_COLOR = Scene.GetCurrentScene()->GetBackColor();

	const uint32 X_SIZE = static_cast<uint32>(SCREEN_WIDTH);
	const uint32 Y_SIZE = static_cast<uint32>(SCREEN_HEIGHT);
	const Size S_SCREEN_SIZE(X_SIZE, Y_SIZE);



	// ※ブロックで囲む
	// シーン描画
	{
		// レンダーターゲット設定
		const ScopedRenderTarget2D target(*sceneView);
		sceneView->clear(BG_COLOR);

		// シーン描画
		DrawRenderer::GetInstance().DrawAll();
		Scene.Draw();
		if(g_GizmoVisible)
			Scene.DrawGizmos();

		Scene.ExecDestroyObjects();				// 破棄予約されているオブジェクトの破棄
		Scene.ExecChangeScene();
	}

	// 輝度抽出
	{
		// レンダーターゲット設定
		const ScopedRenderTarget2D target(*luminance);
		luminance->clear(BG_COLOR);

		// シェーダー設定
		const ScopedCustomShader2D SHADER(*luminancePS);				// シェーダーの適用
		const ScopedRenderStates2D SAMPLER(SamplerState::ClampAniso);	// サンプラーステート

		sceneView->draw();
	}

	// 横方向ブラー
	{
		// レンダーターゲット設定
		const ScopedRenderTarget2D target(*gaussianH);
		gaussianH->clear(BG_COLOR);

		// シェーダー設定
		const ScopedCustomShader2D SHADER(*gaussianHorizontalPS);		// シェーダーの適用
		const ScopedRenderStates2D SAMPLER(SamplerState::ClampAniso);	// サンプラーステート

		luminance->draw();
	}

	// 縦方向ブラー
	{
		// レンダーターゲット設定
		const ScopedRenderTarget2D target(*gaussianV);
		gaussianV->clear(BG_COLOR);

		// シェーダー設定
		const ScopedCustomShader2D SHADER(*gaussianVerticalPS);		// シェーダーの適用
		const ScopedRenderStates2D SAMPLER(SamplerState::ClampAniso);	// サンプラーステート

		gaussianH->draw();
	}

	// バックバッファ
	{
		{
			// シェーダーの適用
			const ScopedCustomShader2D SHADER(*postProcessPS);

			// サンプラーステート
			const ScopedRenderStates2D SAMPLER(SamplerState::ClampAniso);

			// バックバッファに描画
			sceneView->draw();
		}

		{
			// ブルームを加算合成
			const ScopedRenderStates2D blend{ BlendState::Additive };
			gaussianV->draw();
		}
	}
}





// ======================================================================================================================================================
// コントローラーGUI表示 [◆]
// ======================================================================================================================================================
void Game::DrawControllerGUI()
{
	// オフスクリーン描画のためブロックを刻む
	{
		const ColorF BG_COLOR = Palette::Dimgray;

		const ScopedRenderTarget2D target(*controllerGUI.get());
		controllerGUI->clear(BG_COLOR);

		ControllerGUI::Draw();
	}

	// バックバッファに描画
	controllerGUI->draw(SCREEN_WIDTH, 0.f);
}





// ======================================================================================================================================================
// コンソールログの表示 [◆]
// ======================================================================================================================================================
void Game::DrawConsoleLog()
{
#ifdef _DEBUG
	const bool isHover = LogRect.mouseOver();


	auto log = Console::Get();


	{
		if (LogRect.leftClicked())
			Console::Clear();
	}


	// 描画
	{
		// リストの表示
		SimpleGUI::ListBox(*log, LOG_POSITION, LOG_SIZE.x, LOG_SIZE.y);

		// ボタンの表示
		LogRect.draw(ColorF(1.f, (isHover ? 0.f : 0.5f), (isHover ? 0.f : 0.5f), 1.f));
		(*font.get())(U"クリア").drawAt(TextStyle::Outline(0.1, Palette::Black), LogRect.center(), Palette::White);
	}
#endif
}

void Game::UpdateStateDebug()
{
#ifdef _DEBUG
	auto& Game = GameManager::GetInstance();

	if(ChangeTitleButtonRect.leftClicked())
	{
		Game.__AllBulletDestroy();
		Game.__AllEnemyDestroy();
		Game.ChangeGameState(GameState::End);
		SceneController::GetInstance().ChangeScene<SceneTitle>();
	}

	// 以下はゲーム中のみ有効
	if (!Game.GetIsInGame())
		return;

	if (GameClearButtonRect.leftClicked())
	{
		Game.__AllBulletDestroy();
		Game.__AllEnemyDestroy();
		Game.ChangeGameState(GameState::GameClear);
	}

	if(GameOverButtonRect.leftClicked())
	{
		Game.__AllBulletDestroy();
		Game.__AllEnemyDestroy();
		Game.ChangeGameState(GameState::GameOver);
	}

	if (NextStageButtonRect.leftClicked())
	{
		Game.__AllBulletDestroy();
		Game.__AllEnemyDestroy();
		Game.__AddCurrentStageDataToGameData();
		Game.ChangeNextStage();
		Game.Reset();
	}

	if(PrevStageButtonRect.leftClicked())
	{
		Game.__AllBulletDestroy();
		Game.__AllEnemyDestroy();
		if (!Game.__ChangePreviousStage())
		{
			// 変更できなかった場合、タイトルへ戻る
			Game.ChangeGameState(GameState::End);
			SceneController::GetInstance().ChangeScene<SceneTitle>();
			return;
		}
		Game.Reset();
	}

	if (ChangeViewGizmoButtonRect.leftClicked())
	{
		g_GizmoVisible ^= true;
	}
#endif
}

void Game::DrawStateDebugButton()
{
#ifdef _DEBUG
	// ゲームクリアボタン
	if (GameClearButtonRect.mouseOver())
	{
		GameClearButtonRect.draw(ColorF(1.0f, 0.0f, 0.0f, 1.0f));
		GameClearButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	else
	{
		GameClearButtonRect.draw(ColorF(1.0f, 0.5f, 0.5f, 1.f));
		GameClearButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	(*DebugFont.get())(U"ゲームクリア").drawAt(TextStyle::Outline(0.2, Palette::Black), GameClearButtonRect.center(), Palette::White);

	// ゲームオーバーボタン
	if (GameOverButtonRect.mouseOver())
	{
		GameOverButtonRect.draw(ColorF(1.f, 0.0f, 0.0f, 1.f));
		GameOverButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	else
	{
		GameOverButtonRect.draw(ColorF(1.0f, 0.5f, 0.5f, 1.f));
		GameOverButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	(*DebugFont.get())(U"ゲームオーバー").drawAt(TextStyle::Outline(0.2, Palette::Black), GameOverButtonRect.center(), Palette::White);

	// タイトルへ戻るボタン
	if (ChangeTitleButtonRect.mouseOver())
	{
		ChangeTitleButtonRect.draw(ColorF(0.0f, 0.0f, 1.0f, 1.f));
		ChangeTitleButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	else
	{
		ChangeTitleButtonRect.draw(ColorF(0.5f, 0.5f, 1.0f, 1.f));
		ChangeTitleButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	(*DebugFont.get())(U"タイトルへ戻る").drawAt(TextStyle::Outline(0.2, Palette::Black), ChangeTitleButtonRect.center(), Palette::White);

	// 次のステージへボタン
	if (NextStageButtonRect.mouseOver())
	{
		NextStageButtonRect.draw(ColorF(0.0f, 1.0f, 0.0f, 1.f));
		NextStageButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	else
	{
		NextStageButtonRect.draw(ColorF(0.5f, 1.0f, 0.5f, 1.f));
		NextStageButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	(*DebugFont.get())(U"次のステージへ").drawAt(TextStyle::Outline(0.2, Palette::Black), NextStageButtonRect.center(), Palette::White);

	// 前のステージへボタン
	if (PrevStageButtonRect.mouseOver())
	{
		PrevStageButtonRect.draw(ColorF(0.0f, 1.0f, 0.0f, 1.f));
		PrevStageButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	else
	{
		PrevStageButtonRect.draw(ColorF(0.5f, 1.0f, 0.5f, 1.f));
		PrevStageButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	(*DebugFont.get())(U"前のステージへ").drawAt(TextStyle::Outline(0.2, Palette::Black), PrevStageButtonRect.center(), Palette::White);

	// ギズモ表示切替ボタン
	if (ChangeViewGizmoButtonRect.mouseOver())
	{
		ChangeViewGizmoButtonRect.draw(ColorF(1.0f, 1.0f, 0.0f, 1.f));
		ChangeViewGizmoButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	else
	{
		ChangeViewGizmoButtonRect.draw(ColorF(1.0f, 1.0f, 0.5f, 1.f));
		ChangeViewGizmoButtonRect.drawFrame(0.5f, 0.0f, ColorF(0.0f, 0.0f, 0.0f, 1.f));
	}
	(*DebugFont.get())(U"ギズモ表示切替").drawAt(TextStyle::Outline(0.2, Palette::Black), ChangeViewGizmoButtonRect.center(), Palette::White);

#endif
}
