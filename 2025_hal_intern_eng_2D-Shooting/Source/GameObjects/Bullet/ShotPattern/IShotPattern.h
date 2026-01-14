#pragma once
#include "SoundManager.h"
#include "Bullet/BulletPoolObj.h"
#include "SceneController.h"

// ===============================
//  前方宣言
// ===============================
class Actor;

namespace {
	inline constexpr float DEFAULT_WIDE_ANGLE = 45.0f;				// 扇形ショットの角度
	inline constexpr int DEFAULT_WIDESHOT_COUNT = 3;				// 扇形ショットの弾数
	inline constexpr int DEFAULT_SPIRALSHOT_COUNT = 10;				// スパイラルショットの弾数
	inline constexpr float DEFAULT_SPIRAL_ANGLE = 15.0f;			// スパイラルショットの回転角度
	inline constexpr float DEFAULT_SPIRAL_RADIUS = 15.0f;			// 円形ショットの半径
	inline constexpr float DEFAULT_SPIRAL_ANGLE_INCREASE = 0.0f;	// 円形ショットの開始角度
	inline constexpr int DEFAULT_CIRCLESHOT_COUNT = 12;		// 円形ショットの弾数
}

/*
* @brief	IShotPattern クラス
* @details	射撃処理の基底クラス(このクラスが実態を持つことはない)
* @remarks	敵ごとに射撃パターンを変えたい→派生クラスで実装だと敵の数 = パターン数になる / EnemyBaseが肥大化する
* @remarks	→Strategyパターンを使う。継続射撃が必要な場合、この中でActorの射撃中の状態設定も行う
* @author	赤根　和樹
* @date		2025-10-15
*/
class IShotPattern
{
public:
	virtual ~IShotPattern() = default;
	virtual void Shot(Actor* enemy) = 0; // 純粋仮想関数
	virtual void IncreaseShotLevel(void) { m_ShotLevel++; } // 射撃レベルを上げる
	virtual int GetShotLevel(void) const { return m_ShotLevel; } // 射撃レベルを取得
	virtual void SetShotLevel(const int level) { m_ShotLevel = level; } // 射撃レベルを設定

protected:
	IShotPattern(const ColorF& bulletcolor, const int ammo) : m_Ammo(ammo), m_BulletColor(bulletcolor), m_ShotLevel(0) {
		auto Scene = SceneController::GetInstance().GetCurrentScene();
		m_BulletPoolObj = Scene->FindGameObjectOfContainsName<BulletPoolObj>(U"BulletPoolObj");
	}
	int m_Ammo;						// 発射する弾の数
	ColorF m_BulletColor;			// 弾の色
	BulletPoolObj* m_BulletPoolObj; // 弾プールオブジェクト
	int m_ShotLevel;				// 射撃レベル(同一射撃モードを獲得するほど上昇)
};
