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

#include "DrawRenderer.h"
#include "Times.h"

#include "GameObject.h"
#include "RenderComponent.h"
#include "Camera.h"
#include "Volume.h"
#include "DebugTool/DebugInfo.h"
#include <Windows.h>

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// で？すとらくた！！！！！！！！！！！ [◆]
// ======================================================================================================================================================
DrawRenderer::~DrawRenderer()
{
	RemoveAll();
}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void DrawRenderer::Init()
{
	m_TimeBuffer = std::make_unique<CBuffer<Float4>>(1U, Float4::Zero());
	m_TimeSettingBuffer = std::make_unique<CBuffer<Float4>>(2U, Float4::Zero());
	m_ScreenBuffer = std::make_unique<CBuffer<Float4>>(3U, Float4::Zero());
	m_PostProcess = std::make_unique<CBuffer<PostProcess>>(4U, PostProcess());
}





// ======================================================================================================================================================
// 定数バッファの更新 [◆]
// ======================================================================================================================================================
void DrawRenderer::Begin() const
{
	// 時間
	const float t = static_cast<float>(Scene::Time());
	const Float4 shaderTime(t, t * 2.f, t * 3.f, t * 20.f);
	m_TimeBuffer->Update(shaderTime);
	m_TimeBuffer->SendPS();

	// 時間管理
	const float DELTA = static_cast<float>(Times::DeltaTime());
	const float UNSCALED = static_cast<float>(Times::UnscaledDeltaTime());
	const Float4 shaderDeltaTime(DELTA, UNSCALED, Times::timeScale.GetCurrent(), 0.f);
	m_TimeSettingBuffer->Update(shaderDeltaTime);
	m_TimeSettingBuffer->SendPS();

	// スクリーン設定
	const Float4 shaderScreen(SCREEN_WIDTH, SCREEN_HEIGHT, 0.f, 0.f);
	m_ScreenBuffer->Update(shaderScreen);
	m_ScreenBuffer->SendPS();

	// ポストプロセス
	const auto PP = Volume::Main()->GetPostProcess();
	m_PostProcess->Update(PP);
	m_PostProcess->SendPS();
}





// ======================================================================================================================================================
// リストの中身をすべて描画 [◆]
// ======================================================================================================================================================
void DrawRenderer::DrawAll() const
{
	LARGE_INTEGER freq, t0, t1;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&t0);

	Begin();
	const auto tr = Camera::Main().CreateTransformer();

	// すべてのレイヤーを走査
	for (int i = 0; i < LayerGroup_Max; ++i)
		DrawByLayer(static_cast<LayerGroup>(i));

	QueryPerformanceCounter(&t1);
	double elapsedSec = double(t1.QuadPart - t0.QuadPart) / double(freq.QuadPart);
	DebugInfo::SetDrawAllProcessTime(elapsedSec);
}





// ======================================================================================================================================================
// 指定したレイヤーグループの中身をすべて描画 [◆]
// ======================================================================================================================================================
void DrawRenderer::DrawByLayer(LayerGroup layer) const
{
	// レイヤーが無効な値なら返す
	if (!IsValidGroup(layer)) return;

	// 指定されたレイヤーのリストを走査
	for (const auto& component : m_DrawLists[layer])
	{
		// アクティブで、描画可能なら描画
		if (component->IsActive() && component->CanRendering())
		{
			component->GetGameObject()->SendScopedCBuffer();
			component->Draw();
		}
	}
}





// ======================================================================================================================================================
// リストに追加 [◆]
// ======================================================================================================================================================
bool DrawRenderer::AddItem(RenderComponent* component, LayerGroup layer)
{
	// レイヤーが無効な値なら返す
	if (!IsValidGroup(layer)) return false;

	// すでに登録されていれば返す
	if (HasItem(component, layer)) return false;

	// 追加
	m_DrawLists[layer].emplace_back(component);

	// レイヤー順ソート
	m_DrawLists[layer].sort([&](const auto& a, const auto& b) { return a->GetLayer() < b->GetLayer(); });

	return true;
}





// ======================================================================================================================================================
// リストから削除 [◆]
// ======================================================================================================================================================
bool DrawRenderer::RemoveItem(const RenderComponent* component, LayerGroup layer)
{
	// レイヤーが無効な値なら返す
	if (!IsValidGroup(layer)) return false;

	// 登録されていなければ返す
	auto it = FindItem(component, layer);
	if (it == m_DrawLists[layer].end()) return false;

	// 削除
	m_DrawLists[layer].erase(it);
	return true;
}

bool DrawRenderer::RemoveItem(const RenderComponent* component)
{
	// 削除できたかどうか
	bool isRemoved = false;

	// すべてのレイヤーを走査
	for (int i = 0; i < LayerGroup_Max; ++i)
	{
		// 削除結果を加算
		isRemoved |= RemoveItem(component, static_cast<LayerGroup>(i));

		// 削除できたらブレイク！
		if (isRemoved) break;
	}

	return isRemoved;
}

void DrawRenderer::RemoveAll()
{
	for (int i = 0; i < LayerGroup_Max; ++i)
		m_DrawLists[i].clear();
}





// ======================================================================================================================================================
// レイヤーグループのチェック [◆]
// ======================================================================================================================================================
bool DrawRenderer::IsValidGroup(LayerGroup layer) const
{
	return (LayerGroup_Background <= layer && layer < LayerGroup_Max);
}





// ======================================================================================================================================================
// リストから探索 [◆]
// ======================================================================================================================================================
std::list<RenderComponent*>::const_iterator DrawRenderer::FindItem(const RenderComponent* component, LayerGroup layer) const
{
	// レイヤーが無効な値なら返す
	if (!IsValidGroup(layer)) return m_DrawLists[layer].end();

	auto lambda = [&](const auto* c) { return c == component; };
	return std::find_if(m_DrawLists[layer].begin(), m_DrawLists[layer].end(), lambda);
}





// ======================================================================================================================================================
// リストにあるかの検証 [◆]
// ======================================================================================================================================================
bool DrawRenderer::HasItem( RenderComponent* component, LayerGroup layer) const
{
	if (!IsValidGroup(layer)) return false;

	auto lambda = [&](const auto* c) { return c == component; };
	return std::any_of(m_DrawLists[layer].begin(), m_DrawLists[layer].end(), lambda);
}
