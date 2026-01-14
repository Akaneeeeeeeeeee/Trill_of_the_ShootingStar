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

#pragma once

#include "Utility.h"
#include <iostream>
#include <unordered_map>

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 宣言と初期化 [●]

inline constexpr const char32_t* TEXTURE_PATH = U"Assets/Textures/";	// テクスチャのパス

struct TextureKey;

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]





// ======================================================================================================================================================
// テクスチャ [◆]
// ======================================================================================================================================================
class Textures
{
	/**
	* @brief テクスチャデータ
	*/
	struct Data
	{
		Texture data;		// 生データ
		uint sharedCount;	// 共有数

		void Release()
		{
			sharedCount = 0U;
			data.release();
		}
	};



	// 定数
	inline static constexpr uint MAX_AMOUNT = 65535U;		// テクスチャの最大読み込み可能数
	inline static constexpr uint MAX_LOAD_PER_FRAME = 2U;	// フレーム内で読み込める上限数

	// データ
	static std::unordered_map<String, Data> m_Textures;		// テクスチャのデータ
	static std::array<String, MAX_AMOUNT> m_Keys;			// キー

	static bool m_IsPreLoaded;

public:

	// 定数
	inline static constexpr const uint NULL_KEY = 0U;

	static void Preload();
	static void Exit();



	/**
	* @brief テクスチャの解放
	* @param key - テクスチャのインデックス
	*/
	static void Release(TextureKey key);



	/**
	* @brief テクスチャの読み込み
	* @param path - Assets/Textures/以降のパス
	* @return テクスチャのインデックス
	*/
	static TextureKey Load(const String& path);



	/**
	* @brief テクスチャの生データを取得
	* @param key - テクスチャのインデックス
	* @return テクスチャの生データ
	*/
	static const Texture& Get(TextureKey key);
	static const Texture& Get(const String& path);
};





// ======================================================================================================================================================
// テクスチャ用のキー [◆]
// ======================================================================================================================================================
struct TextureKey
{
	uint value;



	inline static TextureKey Empty() { return TextureKey(Textures::NULL_KEY); }

	TextureKey(uint key = 0) : value(key) {}
	TextureKey(const String& path);

	const Texture& Get() const;

	bool IsValid() const { return value != Empty().value; }

	inline void operator=(uint key) { this->value = key; }
	inline bool operator>(uint key) const { return this->value > key; }
	inline bool operator<(uint key) const { return this->value < key; }
	inline bool operator>=(uint key) const { return this->value >= key; }
	inline bool operator<=(uint key) const { return this->value <= key; }
};
