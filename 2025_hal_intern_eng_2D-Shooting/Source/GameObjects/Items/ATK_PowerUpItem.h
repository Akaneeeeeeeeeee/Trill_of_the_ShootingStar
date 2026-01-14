#pragma once
#include "ItemBase.h"


/*
* @brief	ATK_PowerUpItem クラス
* @details	攻撃力アップアイテム
* @author	赤根　和樹
* @date		2025-10-06
*/
class ATK_PowerUpItem final : public ItemBase
{
public:
	ATK_PowerUpItem(const String& name,
		const Vector3& position = Vector3::Zero(), const Vector3& rotaiton = Vector3::Zero(), const Vector3& scale = DEFAULT_ITEM_SCALE,
		const float lifetime = DEFAULT_ITEM_LIFETIME, const float value = DEFAULT_DEF_INCREASE, const float duration = DEFAULT_ITEM_DURATION);
	~ATK_PowerUpItem();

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
	float GetIncreaseValue(void) const { return m_ATKIncrease; }
	void SetIncreaseValue(const float val) { m_ATKIncrease = val; }
	float GetDuration(void) const { return m_Duration; }
	void SetDuration(const float duration) { m_Duration = duration; }

private:
	float m_ATKIncrease;	// 攻撃力増加量
	float m_Duration;		// 効果時間
	float m_DurationOrg;
	int m_SoundCount;
	bool m_IsEffected = false;
};

