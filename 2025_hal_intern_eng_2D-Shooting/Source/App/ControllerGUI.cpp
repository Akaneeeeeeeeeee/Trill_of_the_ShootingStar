// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ コントローラーのGUI ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/08
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "ControllerGUI.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 宣言と初期化 [●]

Polygon MakeGamePadPolygon();



namespace
{
	constexpr int posOffset = -75;
	size_t playerIndex = 0;
	const Array<String> options = Range(1, 4).map([](int32 i) {return U"{}P"_fmt(i); });

	constexpr Ellipse buttonLB{ 210 + posOffset, 150, 50, 24 };
	constexpr Ellipse buttonRB{ 590 + posOffset, 150, 50, 24 };
	const Polygon gamepadPolygon = MakeGamePadPolygon();
	constexpr Circle logo{ 400 + posOffset, 250, 25 };
	constexpr RectF leftTrigger{ 210 + posOffset, 16, 40, 100 };
	constexpr RectF rightTrigger{ 550 + posOffset, 16, 40, 100 };
	constexpr Circle leftThumb{ 230 + posOffset, 250, 35 };
	constexpr Circle rightThumb{ 480 + posOffset, 350, 35 };
	constexpr Circle dPad{ 320 + posOffset, 350, 40 };
	constexpr Circle buttonA{ 570 + posOffset, 300, 20 };
	constexpr Circle buttonB{ 620 + posOffset, 250, 20 };
	constexpr Circle buttonX{ 520 + posOffset, 250, 20 };
	constexpr Circle buttonY{ 570 + posOffset, 200, 20 };
	constexpr Circle buttonView{ 330 + posOffset, 250, 15 };
	constexpr Circle buttonMenu{ 470 + posOffset, 250, 15 };
}

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// 描画処理 [◆]
// ======================================================================================================================================================
void ControllerGUI::Draw()
{
	// 指定したプレイヤーインデックスの XInput コントローラを取得
	auto controller = XInput(playerIndex);

	// L ボタン、R ボタン
	{
		buttonLB.draw(ColorF{ controller.buttonLB.pressed() ? 1.0 : 0.7 });
		buttonRB.draw(ColorF{ controller.buttonRB.pressed() ? 1.0 : 0.7 });
	}

	// 本体
	gamepadPolygon.draw(ColorF{ 0.9 });

	// Xbox ボタン
	{
		if (controller.isConnected())
		{
			Circle{ logo.center, 32 }
			.drawPie((-0.5_pi + 0.5_pi * controller.playerIndex), 0.5_pi, ColorF{ 0.6, 0.9, 0.3 });
		}

		logo.draw(ColorF{ 0.6 });
	}

	// 左トリガー
	{
		leftTrigger.draw(ColorF{ 1.0, 0.25 });
		leftTrigger.stretched((controller.leftTrigger - 1.0) * leftTrigger.h, 0, 0, 0).draw();
	}

	// 右トリガー
	{
		rightTrigger.draw(ColorF{ 1.0, 0.25 });
		rightTrigger.stretched((controller.rightTrigger - 1.0) * rightTrigger.h, 0, 0, 0).draw();
	}

	// 左スティック
	{
		leftThumb.draw(ColorF{ controller.buttonLThumb.pressed() ? 0.85 : 0.5 });
		Circle{ leftThumb.center + 25 * Vec2{ controller.leftThumbX, -controller.leftThumbY }, 20 }.draw();
	}

	// 右スティック
	{
		rightThumb.draw(ColorF{ controller.buttonRThumb.pressed() ? 0.85 : 0.5 });
		Circle{ rightThumb.center + 25 * Vec2{ controller.rightThumbX, -controller.rightThumbY }, 20 }.draw();
	}

	// 方向パッド
	{
		dPad.draw(ColorF{ 0.75 });
		Shape2D::Plus(dPad.r * 0.9, 25, dPad.center).draw(ColorF{ 0.5 });

		const Vec2 direction{
			controller.buttonRight.pressed() - controller.buttonLeft.pressed(),
			controller.buttonDown.pressed() - controller.buttonUp.pressed() };

		if (!direction.isZero())
		{
			Circle{ dPad.center + direction.withLength(25), 15 }.draw();
		}
	}

	// A, B, X, Y ボタン
	{
		buttonA.draw(ColorF{ 0.0, 1.0, 0.3, controller.buttonA.pressed() ? 1.0 : 0.3 });
		buttonB.draw(ColorF{ 1.0, 0.0, 0.3, controller.buttonB.pressed() ? 1.0 : 0.3 });
		buttonX.draw(ColorF{ 0.0, 0.3, 1.0, controller.buttonX.pressed() ? 1.0 : 0.3 });
		buttonY.draw(ColorF{ 1.0, 0.5, 0.0, controller.buttonY.pressed() ? 1.0 : 0.3 });
	}

	// View (Back), Menu (Start) ボタン 
	{
		buttonView.draw(ColorF(controller.buttonView.pressed() ? 1.0 : 0.7));
		buttonMenu.draw(ColorF(controller.buttonMenu.pressed() ? 1.0 : 0.7));
	}

	SimpleGUI::RadioButtons(playerIndex, options, Vec2{ 20, 20 });
}





// ======================================================================================================================================================
// ゲームパッドのポリゴンを作る [◆]
// ======================================================================================================================================================
Polygon MakeGamePadPolygon()
{
	Polygon polygon = Ellipse{ 400 + posOffset, 480, 300, 440 }.asPolygon(64);
	polygon = Geometry2D::Subtract(polygon, Ellipse{ 400 + posOffset, 40, 220, 120 }.asPolygon(48)).front();
	polygon = Geometry2D::Subtract(polygon, Circle{ 400 + posOffset, 660, 240 }.asPolygon(48)).front();
	polygon = Geometry2D::Subtract(polygon, Rect{ 0 + posOffset, 540, 800, 60 }.asPolygon()).front();
	return polygon;
}
