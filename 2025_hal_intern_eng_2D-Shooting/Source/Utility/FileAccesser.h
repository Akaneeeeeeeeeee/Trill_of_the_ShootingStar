/*+===================================================================
	File: FileAccesser.h
	Summary: ファイル操作クラス(セーブ/ロード)
	Author: 青木雄一郎
	Date: 2025/10/03
===================================================================+*/
#pragma once

// ===========================
//  include
// ===========================
#include <fstream>
#include <filesystem>
#include <iostream>
#include <string>
#include <tuple>
#include <list>
#include <Windows.h>

namespace
{
	// is_vector_impl : std::vector型かどうかを判定するためのヘルパーテンプレート
	template<typename T>
	struct is_vector_impl : std::false_type {};

	// std::vectorに対してtrueを返す特殊化
	template<typename... Args>
	struct is_vector_impl<std::vector<Args...>> : std::true_type {};

	// C++20のstd::remove_cvref_tを使ってポインタ型と参照型を取り除く
	template<typename T>
	inline constexpr bool is_vector_v = is_vector_impl<std::remove_cvref_t<T>>::value;
}

class AccessData
{
	friend class FileAccesser;
public:
	AccessData() = default;
	~AccessData() = default;

	void SetFilePath(const std::string& path) { m_FilePath = path; }
	std::string GetFilePath() const { return m_FilePath; }

	/// @brief カーソルを先頭に戻します
	void ResetCursor() { m_Cursor = 0; }

	void SetLineCursor(int line)
	{
		if (line < 0 || line >= m_LineNum)
			return;
		m_LineCursor = line;
	}

	/// @brief 行数を取得します
	/// @return 行の数
	int GetLineNum() const { return m_LineNum; }

	/// @brief 指定された行のデータ数を取得します。
	/// @param line データ数を取得したい行番号。
	/// @return 指定した行のデータ数。行番号が範囲外の場合は -1 を返します。
	int GetDataNumInLine(int line) const
	{
		if (line < 0 || line >= m_LineNum)
			return -1;
		auto itr = m_LineDataNum.begin();
		std::advance(itr, line);
		return *itr;
	}

	int GetDataNumTotal() const
	{
		int total = 0;
		for (const auto& num : m_LineDataNum)
			total += num;
		return total;
	}

	template<typename ...Args>
	void SetSaveData(_In_ Args... args)
	{
		m_IsSave = true;

		std::tuple<Args...> DataTuple(args...);
		std::apply([this](auto&&... elem) {
			std::stringstream ss;
			(([&] {
				using T = std::remove_reference_t<decltype(elem)>;
				if constexpr (std::is_same_v<T, char>)
				{
					if (elem == '\n')
					{
						std::stringstream tmp;
						tmp << ss.str();
						ss.str(""); // クリア
						ss.clear(); // フラグクリア
						ss << tmp.str().erase(tmp.str().size() - 1, 1); // 末尾のカンマ削除
						ss << "\n";
					}
					else
						ss << elem << ",";
				}
				else if constexpr (is_vector_v<T>)
				{
					// 先頭にサイズ情報を追加
					ss << elem.size() << ",";
					// ベクターの中身を追加
					for (const auto& vElem : elem)
						ss << vElem << ",";
				}
				else
					ss << elem << ",";
				}()), ...);
			m_pData += ss.str();
			}, DataTuple);
	}

	template<typename ...Args>
	void GetSaveData(_Inout_ Args*... args)
	{
		if (m_pData.empty())
			return;

		// 引数の数が保存されているデータ数を超えていたら処理しない
		int ArgNum = sizeof...(args);
		int DataLeft = GetDataNumInLine(m_LineCursor) - m_Cursor;
		if (ArgNum > DataLeft || DataLeft < 0)
		{
			OutputDebugStringA("Error: Argument number exceeds saved data count.\n");
			return;
		}

		std::string DataStr = m_pData;

		// 行数を進める
		if (m_LineCursor < m_LineNum)
		{
			int num = 0;
			auto itr = m_LineDataNum.begin();
			for (int i = 0; i < m_LineCursor; ++i, ++itr)
				num += (*itr);

			for(int i = 0; i < num; ++i)
			{
				auto next = DataStr.find(',');
				if (next != std::string::npos)
				{
					DataStr.erase(0, next + 1);
				}
			}
		}

		// 現在のカーソルまでデータを進める
		for (int i = 0; i < m_Cursor; ++i)
		{
			auto next = DataStr.find(',');
			if (next != std::string::npos)
			{
				DataStr.erase(0, next + 1);
			}
		}

		auto PtrTuple = std::make_tuple(args...);

		std::apply([&](auto*... ptrs) {
			// 展開して1個ずつ処理
			auto Data = DataStr; // 文字列コピー
			(([&] {
				bool IsVector = false;
				// カンマ区切りのデータを1個づつ取得
				auto next = Data.find(',');
				std::string part = Data.substr(0, next);

				// if constexpr : コンパイル時に条件分岐(c++17から追加)
				// remove_pointer_t : ポインタ型を外す
				using T = std::remove_pointer_t<decltype(ptrs)>;
				if constexpr (std::is_same_v<T, int>) {
					*ptrs = std::stoi(part);
				}
				else if constexpr (std::is_same_v<T, float>) {
					*ptrs = std::stof(part);
				}
				else if constexpr (std::is_same_v<T, double>) {
					*ptrs = std::stod(part);
				}
				else if constexpr (std::is_same_v<T, std::string>) {
					*ptrs = part;
				}
				else if constexpr (is_vector_v<T>)
				{
					ptrs->clear(); // ベクターをクリア
					size_t vecSize = static_cast<size_t>(std::stoi(part));
					Data.erase(0, next + 1); // サイズ情報を読み込んだのでデータから削除
					++m_Cursor; // サイズ情報を読み込んだのでカーソルを進める
					// ベクターのサイズ分ループ
					for (size_t i = 0; i < vecSize; ++i)
					{
						// 次のデータを取得
						next = Data.find(',');
						part = Data.substr(0, next);
						using V = typename T::value_type;
						if constexpr (std::is_same_v<V, int>) {
							ptrs->push_back(std::stoi(part));
						}
						else if constexpr (std::is_same_v<V, float>) {
							ptrs->push_back(std::stof(part));
						}
						else if constexpr (std::is_same_v<V, double>) {
							ptrs->push_back(std::stod(part));
						}
						else if constexpr (std::is_same_v<V, std::string>) {
							ptrs->push_back(part);
						}
						// 次のデータへ
						if (next != std::string::npos)
						{
							Data.erase(0, next + 1);
							++m_Cursor;
						}
					}
					IsVector = true;
				}

				// 次のデータへ
				if (next != std::string::npos && !IsVector)
				{
					Data.erase(0, next + 1);
					++m_Cursor;
				}
				}()), ...);
			}, PtrTuple);

		// カーソルとラインカーソルの整合性をとる
		if(m_Cursor >= GetDataNumInLine(m_LineCursor))
		{
			m_Cursor = 0;
			++m_LineCursor;
		}
	}

	/// @brief 生データを取得します。
	/// @return メンバー変数 m_pData の値を表す std::string 型の生データ。
	std::string GetRawData() const { return m_pData; }

private:
	bool m_IsSave = false;
	int m_Cursor = 0;
	int m_LineCursor = 0;
	int m_LineNum = 0;
	std::string m_FilePath;
	std::string m_pData;
	std::list<int> m_LineDataNum; // 各行のデータ数リスト
};

class FileAccesser
{
public:
	FileAccesser() = default;
	~FileAccesser() = default;

	/// @brief AccessData オブジェクトの保存または読み込みを行います。
	/// @param Inout_Data 保存または読み込みの対象となる AccessData オブジェクト。処理後に内容が変更される場合があります。
	/// @return 処理が成功した場合は true、失敗した場合は false を返します。
	static bool SaveLoad(_Inout_ AccessData& Inout_Data);

private:
	/// @brief 指定されたAccessDataオブジェクトを保存します。
	/// @param In_Data 保存するAccessDataオブジェクト。
	/// @return 保存が成功した場合はtrue、失敗した場合はfalseを返します。
	static bool Save(_In_ const AccessData& In_Data);

	/// @brief 指定されたAccessData構造体にデータを読み込みます。
	/// @param Out_Data 読み込んだデータを格納するAccessData型の参照。
	/// @return データの読み込みが成功した場合はtrue、失敗した場合はfalseを返します。
	static bool Load(_Inout_ AccessData& Out_Data);

	/// @brief 指定されたAccessDataオブジェクトをCSV形式で保存します。
	/// @param In_Data 保存対象となるAccessDataオブジェクト。
	/// @return 保存が成功した場合はtrue、失敗した場合はfalseを返します。
	static bool CsvSave(_In_ const AccessData& In_Data);

	/// @brief CSVファイルを読み込み、データをAccessData型に格納します。
	/// @param Out_Data 読み込んだCSVデータを格納するAccessData型の参照。
	/// @return CSVの読み込みが成功した場合はtrue、失敗した場合はfalseを返します。
	static bool CsvLoad(_Out_ AccessData& Out_Data);
};
