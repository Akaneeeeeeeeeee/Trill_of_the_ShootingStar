// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□
// 
// [ Easing.cpp ]
// 
// 製作者: 庄司 一路
// 日付:  2025/10/02
// 
// [●] = シーンジャンプ
// [◆] = 関数毎にジャンプ
// 
// □□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□□



// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// プリプロセッサ命令 [●]

#pragma once

// ■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
// 構造体 [●]


/**
 * @brief イージング
 */
namespace Ease
{
	/**
	* @brief イージングの種類
	*/
	enum class Type
	{
		Linear,
		Back,
		Bounce,
		Cubic,
		Circle,
		Elastic,
		Quint
	};

	/**
	 * @brief イージングのインアウト
	 */
	enum class IO
	{
		Linear,
		In,
		Out,
		InOut,
		OutIn
	};

	/**
	* @brief まとめて持っとけるやつ
	*/
	struct Setting
	{
		IO io;
		Type type;



		Setting(IO io = IO::Linear, Type type = Type::Linear);

		/**
		* @brief イーズ補正
		*/
		double Adjust(double x) const;
	};





	/**
	 * @brief 自由なイージングを指定する
	 * @param x - 値（0~1）
	 * @param io - インかアウトか
	 * @param ease - イージングタイプ
	 * @return イーズがかかった値
	 */
	double Easing(double x, const Ease::IO& io, const Ease::Type& ease);

	double InBounce(double);				// 弾性イーズイン
	double InCubic(double);				// 矩形イーズイン
	double InCirc(double);				// 丸形イーズイン
	double InElastic(double);			// 慣性イーズイン
	double InQuint(double);				// クイントイーズイン
	double InBack(double);				// バックイーズイン

	double OutBounce(double);			// 弾性イーズアウト
	double OutCubic(double);				// 矩形イーズアウト
	double OutCirc(double);				// 丸形イーズアウト
	double OutElastic(double);			// 慣性イーズアウト
	double OutQuint(double);				// クイントイーズアウト
	double OutBack(double);				// バックイーズアウト

	double InOutBounce(double);
	double InOutCubic(double);			// 矩形イーズインイーズアウト
	double InOutCirc(double);			// 丸形イーズインイーズアウト
	double InOutElastic(double);			// 慣性イーズインイーズアウト
	double InOutQuint(double);			// クイントイーズインイーズアウト
	double InOutBack(double);			// バックイーズインイーズアウト

	double OutInQuint(double);			// クイントイーズアウトイーズイン

};
