// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ テクスチャのプーリング ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/21
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#include "Textures.h"

#include "DebugTool/Console.h"

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 宣言と初期化 [●]

std::unordered_map<String, Textures::Data> Textures::m_Textures;
std::array<String, Textures::MAX_AMOUNT> Textures::m_Keys;

bool Textures::m_IsPreLoaded = false;

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 関数 [●]





// ======================================================================================================================================================
// こん！すとらくた！！！！！！！！ [◆]
// ======================================================================================================================================================
TextureKey::TextureKey(const String& path)
	: value(Textures::Load(path).value)
{

}





// ======================================================================================================================================================
// 初期化処理 [◆]
// ======================================================================================================================================================
void Textures::Preload()
{
	if (m_IsPreLoaded) return;

	const String TP = String(TEXTURE_PATH);
	std::vector<String> PATHS =
	{
		U"Objects/Enemies/weak.png",
		U"Objects/Enemies/normal.png",
		U"Objects/Enemies/strong.png",
		U"Objects/Enemies/boss.png",
		U"Objects/Enemies/obstacle.png",
		U"UI/Pause/title.png",
		U"UI/Stage/start_text.png",
		U"UI/Stage/phase_text.png",
		U"UI/Stage/phase_num.png",
		U"UI/Status/main.png",
		U"UI/Status/dummy.png",
		U"UI/Status/hp_bar_bg.png",
		U"UI/Status/hp_player_bg.png",
		U"UI/Status/hp_player_dummy.png",
		U"UI/Status/hp_player.png",
		U"UI/Status/player_icon.png",
		U"Ambient/stage_background.png",
		U"Ambient/ForeObject/cloud.png",
		U"Particles/explode.png",
		U"Particles/heal.png",
		U"Particles/power_up.png",
		U"Particles/shield.png",
		U"Particles/charge.png",
	};

	for (const auto& p : PATHS)
		Load(p);

	m_IsPreLoaded = true;
}





// ======================================================================================================================================================
// 終了処理 [◆]
// ======================================================================================================================================================
void Textures::Exit()
{
	// 要素数分ループ
	for (int i = 1; i < MAX_AMOUNT; i++)
		if (m_Keys[i][0]) m_Keys[i] = U"\0";	// キーがあれば空に

	m_Textures.clear();
}





// ======================================================================================================================================================
// テクスチャの読み込み [◆]
// ======================================================================================================================================================
TextureKey Textures::Load(const String& path)
{
	const String TEXTURE_STR = String(TEXTURE_PATH) + path;

	// 要素数分ループ
	for (uint i = 1; i < MAX_AMOUNT; i++)
	{
		// 既にあれば返す
		if (m_Keys[i] == path)
		{
			m_Textures[path].sharedCount++;
			return i;
		}

		// 使用中なら次へ
		if (m_Keys[i][0]) continue;



		// 読み込み
		TextureAsset::Register(path, TEXTURE_STR);
		TextureAsset::LoadAsync(path);
		m_Textures[path].data = Texture(TEXTURE_STR);

		if (!m_Textures[path].data.isEmpty())
		{
			m_Textures[path].sharedCount = 1;

			// 入ってなかったら返す
			if (!m_Textures[path].data)
			{
				System::MessageBoxOK(U"読み込み失敗！", TEXTURE_STR + U"は正しくありません！");
				return NULL_KEY;
			}

			Console::Log(U"✅Loaded： " + TEXTURE_STR);

			// キーにパスを渡す
			m_Keys[i] = path;
			return i;
		}
	}

	// 空きが見つからなければ
	System::MessageBoxOK(U"読み込み上限です！", TEXTURE_STR + U"は正しくありません！");
	return NULL_KEY;
}





// ======================================================================================================================================================
// テクスチャの解放 [◆]
// ======================================================================================================================================================
void Textures::Release(TextureKey key)
{
	// 正しいインデックスであれば
	if (key > NULL_KEY && key < MAX_AMOUNT)
	{
		// 共有カウントが0なら
		if (--m_Textures[m_Keys[key.value]].sharedCount == 0)
		{
			m_Textures[m_Keys[key.value]].Release();	// 解放
			m_Keys[key.value] = U"\0";					// 文字列を空に
		}
	}
}





// ======================================================================================================================================================
// テクスチャの取得 [◆]
// ======================================================================================================================================================
const Texture& TextureKey::Get() const
{
	return Textures::Get(*this);
}

const Texture& Textures::Get(const String& path)
{
	return Get(Load(path));
}

const Texture& Textures::Get(TextureKey key)
{
	return m_Textures[m_Keys[key.value]].data;
}
