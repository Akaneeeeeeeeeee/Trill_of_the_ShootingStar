#pragma once
#include "ItemBase.h"


/*
* @brief	HP_RecoveryItem クラス
* @details	体力回復アイテム
* @author	赤根　和樹, 青木雄一郎
* @date		2025-10-06
*/
class HP_RecoveryItem final : public ItemBase
{
public:
	HP_RecoveryItem(const String& name,
		const Vector3& position = Vector3::Zero(), const Vector3& rotation = Vector3::Zero(), const Vector3& scale = DEFAULT_ITEM_SCALE,
		const float lifetime = DEFAULT_ITEM_LIFETIME,
		const float value = DEFAULT_HP_RECOVERY);
	~HP_RecoveryItem();

	void Init(void) override;			// 初期化
	void Update(void) override;			// 更新
	void LateUpdate(void) override;		// 更新(後)
	void Draw(void) const override;		// 描画
	void Uninit(void) override;			// 終了

	void ApplyEffect(void) override; // 効果適用

	// 当たり判定系
	void OnTriggerEnter(ColliderComponent* other) override;
	void OnTriggerStay(ColliderComponent* other) override;
	void OnTriggerExit(ColliderComponent* other) override;

	// アクセサー
	void SetHealingValue(const float healing) { m_HealingValue = healing; }
	float GetHealingValue(void) const { return m_HealingValue; }

private:
	float m_HealingValue; // 回復量
};

