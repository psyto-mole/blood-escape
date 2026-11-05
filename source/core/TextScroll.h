#pragma once
/* === 文字送り処理のヘッダファイル === */

#include <string>
#include <vector>
#include "DxLib.h"
#include "Font.h"


#define DownArrowHeightMax		5	// 下向き矢印の高さの最大値
#define DownArrowMoveInterval	10	// 下向き矢印が動く間隔
#define DownArrowMoveDistance	1	// 下向き矢印が1回の移動で動く幅

/* --- 文字送り機能付きで文章を描画するクラス --- */
class TextPrinter
{
private:
	std::vector<std::string> messageMatrix;		// 文章一覧

	size_t currentMessage;		// 現在表示している文章番号
	size_t displayPosition;		// 何バイト目まで表示するか

	int scrollTimer;		// 文字送り用タイマー
	int scrollInterval;		// 文字送りの間隔

	int arrowTimer;		// 下向き矢印のタイマー
	int arrowHeight;	// 下向き矢印の高さ

public:
	TextPrinter();	// コンストラクタ

	void SetMessages(const std::vector<std::string>& messages);		// 文章を設定するメソッド

	void Update();															// 文字送り機能付き文章の更新メソッド
	void Draw(int x, int y, Font_Align align, int color, int fontHandle);	// 文字送り機能付き文章の描画メソッド

	void AdvanceText();								// 文章を進めるメソッド(Enterキーが押されたときに実行する)
	void SkipScroll(const std::string& message);	// 文字送りを飛ばすメソッド
	void ChangeText();								// 文章を変えるメソッド

	void UpdateDownArrow();		// 下向き矢印のを更新するメソッド
	void MoveDownArrow();		// 下向き矢印を動かすメソッド

	bool IsCurrentMessageFinished() const;	// 現在の文章が最後まで表示されたかを判定するメソッド
	bool IsAllMessageFinished() const;		// 全ての文章が最後まで表示されたかを判定するメソッド
	int GetCurrentMessageNumber() const;	// 現在表示されている文章の文章番号を取得するメソッド

private:
	size_t GetCharacterByte(size_t pos) const;	// 現在位置の文字のバイトを取得するメソッド
};