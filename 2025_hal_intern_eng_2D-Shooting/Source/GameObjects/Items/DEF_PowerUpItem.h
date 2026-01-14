#pragma once
#include "ItemBase.h"


/*
* @brief	DEF_PowerUpItem クラス
* @details	防御力アップアイテム
* @author	赤根　和樹
* @date		2025-10-06
*/
class DEF_PowerUpItem final : public ItemBase
{
public:
	DEF_PowerUpItem(const String& name,
		const Vector3& position = Vector3::Zero(), const Vector3& rotaiton = Vector3::Zero(), const Vector3& scale = DEFAULT_ITEM_SCALE,
		const float lifetime = DEFAULT_ITEM_LIFETIME, const float value = DEFAULT_DEF_INCREASE, const float duration = DEFAULT_ITEM_DURATION);
	~DEF_PowerUpItem();

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override;		// 更新(後)
	void Draw(void) const override;		// 描画
	void Uninit(void) override;			// 終了

	void ApplyEffect(void) override; // 効果適用
	void RemoveEffect(void) override; // 効果解除

	// 当たり判定系
	void OnTriggerEnter(ColliderComponent* other) override;
	void OnTriggerStay(ColliderComponent* other) override;
	void OnTriggerExit(ColliderComponent* other) override;

	// アクセサー
	float GetIncreaseValue(void) const { return m_DEFIncrease; }
	void SetIncreaseValue(const float val) { m_DEFIncrease = val; }
	float GetDuration(void) const { return m_Duration; }
	void SetDuration(const float time) { m_Duration = time; }

private:
	float m_DEFIncrease;	// 防御力増加量
	float m_Duration;		// 効果時間
	float m_DurationOrg;	// 効果時間(元)
	int m_SoundCount;		// 効果音再生用カウント
	bool m_IsEffected = false;		// 効果が適用されているかどうか
};
