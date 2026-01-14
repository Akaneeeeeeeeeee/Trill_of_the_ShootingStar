#pragma once
#include "Config.h"

// エイリアス
using Vector3 = Vector3D<float>;
using Vector2 = Vector2D<float>;

/**
* @brief  Transform クラス
* @details 位置、回転、スケールを管理し、ワールド行列を生成する
* @author  赤根　和樹
* @date    2025-10-02
*/
class Transform
{
public:
	Transform(const Vector3& position = Vector3::Zero(), const Vector3& rotation = Vector3::Zero(), const Vector3& scale = Vector3::One())
		: m_Position(position), m_Rotation(rotation), m_Scale(scale){
	};
	~Transform() = default;

	// ゲッター
	Vector3 GetPosition(void) const { return m_Position; }
	Vector2 GetPosition2D(void) const { return Vector2(m_Position.x, m_Position.y); }
	Vector3 GetRotation(void) const { return ToDegrees(m_Rotation); }
	float GetRotationZ(void) const { return ToDegrees(m_Rotation.z); }
	Vector3 GetScale(void) const { return m_Scale; }
	Vector2 GetScale2D(void) const { return Vector2(m_Scale.x, m_Scale.y); }
	// 半径を取得(円形当たり判定用。現状(10/8時点)では正円想定なのでスケールの片方の値を返す)
	// 問題あれば(m_Scale.x + m_Scale.y) * 0.5f みたいな感じに変更
	float GetRadius(void) const { return std::abs(m_Scale.x * 0.5f); }
	// 4x4のワールド行列を取得
	Mat4x4 GetWorldMatrix(void) const {
		Mat4x4 scale = Mat4x4::Scale(m_Scale);
		Mat4x4 rotation = Mat4x4::RotateX(m_Rotation.x) * Mat4x4::RotateY(m_Rotation.y) * Mat4x4::RotateZ(m_Rotation.z);
		Mat4x4 position = Mat4x4::Translate(m_Position);
		return position * rotation * scale;
	}

	// セッター
	void SetPosition(const Vector3& position) { m_Position = position; }
	void SetRotation(const Vector3& rotation) { m_Rotation = ToRadians(rotation); }
	void SetScale(const Vector3& scale) { m_Scale = scale; }

	// 座標、回転は0、スケールは1のTransformを返す
	static Transform One(void) noexcept {
		return Transform(Vector3::Zero(), Vector3::Zero(), Vector3::One());
	}

	// 全ての値が0のTransformを返す
	static Transform Zero(void) noexcept {
		return Transform(Vector3::Zero(), Vector3::Zero(), Vector3::Zero());
	}

private:
	Vector3 m_Position;		// 位置
	Vector3 m_Rotation;		// 回転(内部的にはラジアンで保持し、アクセス時は角度変換する)
	Vector3 m_Scale;		// スケール
};
