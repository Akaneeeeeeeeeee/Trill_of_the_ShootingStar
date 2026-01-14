#pragma once
#include "ItemBase.h"


/*
* @brief	LifeStock_RecoveryItem クラス
* @details	残機回復アイテム
* @author	赤根　和樹
* @date		2025-10-06
*/
class LifeStock_RecoveryItem final : public ItemBase
{
public:
	LifeStock_RecoveryItem(const String& name,
		const Vector3& position = Vector3::Zero(), const Vector3& rotation = Vector3::Zero(), const Vector3& scale = DEFAULT_ITEM_SCALE,
		const float lifeTime = DEFAULT_ITEM_LIFETIME,
		int restockvalue = DEFAULT_LIFESTOCK_RECOVERY);
	~LifeStock_RecoveryItem();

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
	int GetReStockValue(void) const { return m_ReStockValue; }
	void SetReStockValue(const int value) { m_ReStockValue = value; }

private:
	int m_ReStockValue; // 回復量
};

