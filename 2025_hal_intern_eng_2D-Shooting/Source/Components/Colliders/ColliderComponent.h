/*+===================================================================
	File: ColliderComponent.h
	Summary: 当たり判定コンポーネント
	Author: 青木雄一郎
	Date: 2025/10/07
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include "Component.h"

enum class ColliderType : unsigned int
{
	None = 0,
	Circle,
	MAX,
};

enum class ColliderTag : unsigned int
{
	None = 0,
	Player,
	Enemy,
	PlayerBullet,
	EnemyBullet,
	Item,
	Obstacle,
	MAX,
};


class ColliderComponent : public Component
{
	friend class ColliderManager;
public:
	ColliderComponent(uint layer = 0U, ColliderTag In_Tag = ColliderTag::None);
	virtual ~ColliderComponent() = default;
	virtual void Awake() override {}			// 初期化処理
	virtual void Start() override;			// 開始処理
	virtual void Update() override;			// 更新処理
	virtual void Exit() override;				// 終了処理
	virtual void OnDrawGizmos() const override {}	// ギズモ描画処理
	virtual String Name() const override = 0;	// 名前の取得

	inline const ColorF& GetWireFrameColor() const { return m_WireFrameColor; } // ワイヤーフレームの色の取得
	inline void SetWireFrameColor(_In_ const ColorF& In_Color) { m_WireFrameColor = In_Color; } // ワイヤーフレームの色の設定

	inline const float& GetWireFrameInnerThickness() const { return m_WireFrameInnerThickness; } // ワイヤーフレームの内側の太さの取得
	inline void SetWireFrameInnerThickness(_In_ const float In_Thickness) { m_WireFrameInnerThickness = In_Thickness; } // ワイヤーフレームの内側の太さの設定
	inline const float& GetWireFrameOuterThickness() const { return m_WireFrameOuterThickness; } // ワイヤーフレームの外側の太さの取得
	inline void SetWireFrameOuterThickness(_In_ const float In_Thickness) { m_WireFrameOuterThickness = In_Thickness; } // ワイヤーフレームの外側の太さの設定

	inline void SetTag(_In_ const ColliderTag In_Tag) noexcept { m_Tag = In_Tag; } // 当たり判定のタグの設定

	/// @brief 他のコライダーとの衝突をチェックします。
	/// @param In_Other 衝突判定を行う対象の ColliderComponent へのポインタ。
	bool CheckCollision(_In_ ColliderComponent* In_Other);

protected:
	/// @brief 短形に重なっているか(４分木用)
	/// @param In_Rect 重なり判定を行う対象の矩形。
	/// @return 矩形が重なっていれば true、そうでなければ false を返します。
	virtual bool CheckOverlapRect(_In_ const Rect& In_Rect) = 0;

	/// @brief 自身と円形当たり判定の衝突判定
	/// @param In_Other 相手の当たり判定コンポーネント
	/// @return 衝突しているかどうか(true: 衝突している, false: 衝突していない)
	virtual bool IsHitCollisionCircle(_In_ ColliderComponent* In_Other) = 0;

private:
	/// @brief 他のコライダーが接触したときに呼び出されるコールバック関数です。
	/// @param In_Other 接触した ColliderComponent へのポインタ。
	void CallBackEnter(_In_ ColliderComponent* In_Other);
	/// @brief 他のコライダーが接触し続けている間に呼び出されるコールバック関数です。
	/// @param In_Other 接触している ColliderComponent へのポインタ。
	void CallBackStay(_In_ ColliderComponent* In_Other);
	/// @brief 他のコライダーが離れたときに呼び出されるコールバック関数です。
	/// @param In_Other 離れた ColliderComponent へのポインタ。
	void CallBackExit(_In_ ColliderComponent* In_Other);

protected:
	ColliderTag m_Tag; // 当たり判定のタグ
	ColliderType m_Type; // 当たり判定の形状
	ColorF m_WireFrameColor; // ワイヤーフレームの色
	float m_WireFrameInnerThickness; // ワイヤーフレームの内側の太さ
	float m_WireFrameOuterThickness; // ワイヤーフレームの外側の太さ
};
