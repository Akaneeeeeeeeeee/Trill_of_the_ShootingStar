#pragma once
#include "GameObject.h"
#include "CircleComponent.h"
#include "SoundManager.h"

// ===================================
//  前方宣言
// ===================================
class Player;

namespace {
	inline constexpr Vector3 DEFAULT_ITEM_SCALE = Vector3(40.0f, 40.0f, 1.0f);	// アイテムのデフォルトスケール
	inline constexpr float DEFAULT_HP_RECOVERY = 10.0f;							// 体力回復アイテムの回復量
	inline constexpr int DEFAULT_LIFESTOCK_RECOVERY = 1;						// 残機回復アイテムの回復量
	inline constexpr float DEFAULT_ATK_INCREASE = 5.0f;							// 攻撃力アップアイテムの攻撃力増加量
	inline constexpr float DEFAULT_DEF_INCREASE = 5.0f;							// 防御力アップアイテムの防御力増加量
	inline constexpr float DEFAULT_ITEM_DURATION = 5.0f;						// アイテムの効果時間
	inline constexpr float DEFAULT_ITEM_LIFETIME = 7.0f;						// アイテムの存在時間
}

/*
* @brief	ItemBase クラス
* @details	アイテムの基底クラス(このクラスが実態を持つことはない)
* @author	赤根　和樹, 青木雄一郎
* @date		2025-10-06
*/
class ItemBase : public GameObject
{
public:
	virtual ~ItemBase() {};

	virtual void Init(void) override = 0;			// 初期化
	virtual void Update(void) override;				// 更新
	virtual void LateUpdate(void) override = 0;		// 更新(後)
	virtual void Draw(void) const override = 0;		// 描画
	virtual void Uninit(void) override = 0;			// 終了
	virtual void Destroy(void) override;			// 破棄

	virtual void SetActor(_In_ Player* In_Player);	// 取得通知
	virtual void ApplyEffect(void) = 0;				// 効果適用
	virtual void RemoveEffect(void) {};				// 効果解除(必要なら派生先で実装)
	virtual void GetLifetime(float& out_lifetime) const { out_lifetime = m_LifeTime; }	// 存在時間取得

	// 当たり判定系(ここでは実装しないので純粋仮想)
	virtual void OnTriggerEnter(ColliderComponent* other) override = 0;
	virtual void OnTriggerStay(ColliderComponent* other) override = 0;
	virtual void OnTriggerExit(ColliderComponent* other) override = 0;

protected:
	ItemBase(const String& name,
		const float lifeTime = DEFAULT_ITEM_LIFETIME,
		const Vector3& position = Vector3::Zero(), const Vector3& rotation = Vector3::Zero(), const Vector3& scale = DEFAULT_ITEM_SCALE)
		: GameObject(name, position, rotation, scale), m_LifeTime(lifeTime), m_pPlayer(nullptr), m_IsCollected(false) {};

	Player* m_pPlayer;		// プレイヤーオブジェクトへのポインタ
	float m_LifeTime;		// 存在時間
	bool m_IsCollected;		// 取得されたかどうか
};


