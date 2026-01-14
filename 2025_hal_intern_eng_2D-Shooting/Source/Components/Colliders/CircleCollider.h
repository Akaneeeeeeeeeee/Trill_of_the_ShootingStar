/*+===================================================================
	File: CircleCollider.h
	Summary: 円の当たり判定コンポーネント
	Author: 青木雄一郎
	Date: 2025/10/07
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "ColliderComponent.h"

class CircleCollider : public ColliderComponent
{
public:
	CircleCollider(uint layer = 0U,ColliderTag In_Tag = ColliderTag::None);
	virtual ~CircleCollider() = default;
	void Awake() override;			// 初期化処理

	void OnDrawGizmos() const override;	// ギズモ描画処理

	String Name() const override;	// 名前の取得

	inline void SetRadiusRate(_In_ const float rate) { m_RadiusRate = rate; } // 半径の設定

	inline const float GetRadiusRate() const { return m_RadiusRate; } // 半径の倍率の取得

	/// @brief 半径率を変更します。
	/// @param In_RadiusRate 新しい半径率。
	/// @details この関数は、現在のスケールに基づいて半径を再計算します。
	void ChangeRadiusRate(_In_ const float In_RadiusRate); // 半径の倍率の変更

protected:

	bool CheckOverlapRect(_In_ const Rect& In_Rect) override; // 矩形に重なっているか(４分木用)

	/// @brief 自身と円形当たり判定の衝突判定
	/// @param In_Other 相手の当たり判定コンポーネント
	/// @return 衝突しているかどうか(true: 衝突している, false: 衝突していない)
	bool IsHitCollisionCircle(_In_ ColliderComponent* In_Other) override;

private:
	float m_RadiusRate;	// 半径の倍率
};
