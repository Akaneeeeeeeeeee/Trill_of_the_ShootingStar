// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
//
// [ 描画管理クラス ]
//
// 製作者: 庄司 一路
// 日付:  2025/10/03
//
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
//
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

#include <array>
#include "Singleton.h"
#include "Utility.h"
#include "Config.h"
#include "PostProcess.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// 定数バッファ [◆]
// ======================================================================================================================================================
template<typename T>
class CBuffer
{
	ConstantBuffer<T> cbuffer;
	uint slot;

public:

	template<typename ...Args>
	CBuffer(uint slot, Args... args)
		: cbuffer(args...)
		, slot(slot)
	{}

	inline void Update(const T& elem)
	{
		cbuffer->operator=(elem);
	}

	inline void SendVS() const
	{
		Graphics2D::SetVSConstantBuffer(slot, cbuffer);
	}

	inline void SendPS() const
	{
		Graphics2D::SetPSConstantBuffer(slot, cbuffer);
	}
};





// ======================================================================================================================================================
// レイヤーグループ [◆]
// ======================================================================================================================================================
enum LayerGroup : size_t
{
	LayerGroup_Background = 0,	// 背景
	LayerGroup_Midground,		// 中景
	LayerGroup_Particle,		// パーティクル
	LayerGroup_Foreground,		// 前景
	LayerGroup_UI,				// UI
	LayerGroup_Transition,		// トランジション
	LayerGroup_Debug,			// デバッグ描画

	LayerGroup_Max,				// 最大数
};





// ======================================================================================================================================================
// 描画レンダラー [◆]
// ======================================================================================================================================================
class DrawRenderer : public Singleton<DrawRenderer>
{
	friend class Singleton<DrawRenderer>;
	std::array<std::list<class RenderComponent*>, LayerGroup_Max> m_DrawLists;

	// 定数バッファ
	std::unique_ptr<CBuffer<Float4>> m_TimeBuffer;			// 時間
	std::unique_ptr<CBuffer<Float4>> m_TimeSettingBuffer;	// 時間管理
	std::unique_ptr<CBuffer<Float4>> m_ScreenBuffer;		// スクリーン設定
	std::unique_ptr<CBuffer<PostProcess>> m_PostProcess;	// ポストプロセス

public:

	void Init();
	void Begin() const;

	/**
	* @brief リストの中身をすべて描画
	*/
	void DrawAll() const;


	/**
	* @brief 指定したレイヤーグループの中身をすべて描画
	* @param layer - 描画するレイヤーグループ
	*/
	void DrawByLayer(LayerGroup layer) const;



	/**
	* @brief 新たに描画コンポーネントを登録
	* @param component - 登録する描画コンポーネント
	* @param layer - 登録する描画コンポーネントを登録するレイヤーグループ
	* @return 登録できたかどうか
	*/
	bool AddItem(RenderComponent* component, LayerGroup layer);

	/**
	* @brief 登録されている描画コンポーネントを削除
	* @param component - 削除する描画コンポーネント
	* @param layer - 削除する描画コンポーネントが登録されているレイヤーグループ
	* @return 削除できたかどうか
	*/
	bool RemoveItem(const RenderComponent* component, LayerGroup layer);
	bool RemoveItem(const RenderComponent* component);

	/**
	* @brief 登録されている描画コンポーネントすべてを削除
	*/
	void RemoveAll();

private:

	DrawRenderer() {}
	~DrawRenderer() override;

	/**
	* @brief レイヤーグループが有効な値かどうか
	* @param layer - チェックするレイヤーグループ
	* @return 有効な値かどうか
	*/
	bool IsValidGroup(LayerGroup layer) const;

	/**
	* @brief 指定の描画コンポーネントを指定のレイヤーグループから走査
	* @param component - 探索する描画コンポーネント
	* @param layer - 探索する描画コンポーネントが登録されているレイヤーグループ
	* @return リストのイテレータ（見つからなかった場合は末尾を返す）
	*/
	std::list<RenderComponent*>::const_iterator FindItem(const RenderComponent* component, LayerGroup layer) const;

	/**
	* @brief 指定の描画コンポーネントが指定のレイヤーグループに登録されているかどうか
	* @param component - 探索する描画コンポーネント
	* @param layer - 探索する描画コンポーネントが登録されているレイヤーグループ
	* @return 登録されているかどうか
	*/
	bool HasItem( RenderComponent* component, LayerGroup layer) const;
};
