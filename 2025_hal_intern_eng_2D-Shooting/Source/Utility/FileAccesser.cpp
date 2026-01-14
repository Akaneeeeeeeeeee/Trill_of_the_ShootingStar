/*+===================================================================
	File: FileAccesser.cpp
	Summary: ファイル操作クラス(セーブ/ロード)
	Author: 青木雄一郎
	Date: 2025/10/03
===================================================================+*/
#include "FileAccesser.h"

bool FileAccesser::SaveLoad(_Inout_ AccessData& Inout_Data)
{
	if(Inout_Data.m_FilePath.empty())
		return false;

	if(Inout_Data.m_IsSave)
		return Save(Inout_Data);
	else
		return Load(Inout_Data);
}


bool FileAccesser::Save(_In_ const AccessData& In_Data)
{
	if (std::strstr(In_Data.m_FilePath.c_str(), ".csv"))
		return CsvSave(In_Data);

	return false;
}

bool FileAccesser::Load(_Inout_ AccessData& Out_Data)
{
	if(std::strstr(Out_Data.m_FilePath.c_str(), ".csv"))
		return CsvLoad(Out_Data);

	return false;
}

bool FileAccesser::CsvSave(_In_ const AccessData& In_Data)
{
	std::fstream fs(In_Data.m_FilePath, std::ios::out);

	if (fs.is_open())
	{
		fs << In_Data.m_pData;
		fs.close();
		return true;
	}

	return false;
}

bool FileAccesser::CsvLoad(_Out_ AccessData& Out_Data)
{
	std::fstream fs(Out_Data.m_FilePath, std::ios::in);

	if (fs.is_open())
	{
		std::string line;
		// すべての行を読み込む
		for (; std::getline(fs, line);)
		{
			Out_Data.m_pData += line + ",";
			++Out_Data.m_LineNum;
			// 読み込んだ行のデータ数をカウント
			int dataCount = static_cast<int>(std::count(line.begin(), line.end(), ',') + 1); // カンマの数 + 1 がデータ数
			Out_Data.m_LineDataNum.push_back(dataCount);
		}
		fs.close();
		return true;
	}

	return false;
}
