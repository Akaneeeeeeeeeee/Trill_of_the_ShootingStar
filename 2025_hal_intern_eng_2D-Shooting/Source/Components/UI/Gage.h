// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ ゲージオブジェクト ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/15
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include "GameObject.h"

#include "SliderFloat.h"
#include "DrawRenderer.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// ゲージオブジェクト [◆]
// ======================================================================================================================================================
class Gage : public GameObject
{
public:

	/**
	* @brief ピボットの設定
	*/
	enum class Pivot
	{
		Right = 0,
		Left,
		Up,
		Down
	};

private:

	inline static uint gageAmount = 0U;

	Pivot m_Pivot;
	class RectComponent* m_Rect;

	std::unique_ptr<CBuffer<Float4>> m_CBuffer;

public:

	SliderFloat slider;



	Gage(const String& name = U"Gage", const SliderFloat& slider = SliderFloat(100.f), const Float3& position = Float3::Zero(), const Float3& eulerAngles = Float3::Zero(), const Float3& scale = Float3::One() * 300.f);

	void Update() override;
	void SendScopedCBuffer() const override;
	void Uninit() override;

	void Destroy() override;


	/**
	* @brief 矩形コンポーネントの取得
	* @return 矩形コンポーネント
	*/
	inline RectComponent* GetRect() const { return m_Rect; }



	/**
	* @brief ピボットの変更
	* @param pivot - 新しいピボット
	*/
	inline void ChangePivot(Pivot pivot) { m_Pivot = pivot; }
};
