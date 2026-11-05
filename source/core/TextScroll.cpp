/* === 文字送り処理のソースファイル ==== */

#include "TextScroll.h"
#include "GameManager.h"
#include "Color.h"
#include "Font.h"
#include "Image.h"
#include "Sound.h"


/* --- コンストラクタ --- */
TextPrinter::TextPrinter()
{
	currentMessage = 0;		// 現在表示している文章番号の初期化
	displayPosition = 0;	// 表示するバイト数の初期化

	scrollTimer = 0;		// 文字送り用タイマーの初期化
	scrollInterval = 5;		// 文字送りの間隔の初期化

	arrowHeight = 0;	// 下向き矢印の高さを初期化
	arrowTimer = 0;		// 下向き矢印のタイマーを初期化
}

/* --- 文章を設定するメソッド-- - */
void TextPrinter::SetMessages(const std::vector<std::string>& messages)
{
	messageMatrix = messages;	// 文章を設定

	currentMessage = 0;		// 表示する文章を最初に戻す
	displayPosition = 0;	// 表示するバイト数を初期化

	scrollTimer = 0;	// タイマーを初期化

	return;
}

/* --- 文字送り機能付き文章の更新メソッド-- - */
void TextPrinter::Update()
{
	if (IsAllMessageFinished())		// 全ての文章が表示されている
	{
		return;		// 何もせずに処理を終了
	}

	if (IsCurrentMessageFinished())		// 現在の文章が最後まで表示されている
	{
		UpdateDownArrow();	// 下向き矢印を更新

		return;		// 何もせずに処理を終了
	}

	scrollTimer++;	// タイマーを1加算

	if (scrollTimer >= scrollInterval)	// タイマー(経過フレーム)が文字送りの間隔に達したら
	{
		displayPosition += GetCharacterByte(displayPosition);	// 現在表示している文字のバイト数だけ進める
	
		scrollTimer = 0;	// タイマーを0に戻す

		Sound_Play(SE_TextScroll);	// 文字送りのSEを再生
	}

	return;
}

/* --- 文字送り機能付き文章の描画メソッド-- - */
void TextPrinter::Draw(int x, int y, Font_Align align, int color, int fontHandle)
{
	if (messageMatrix.empty())	// 文章が存在しなければ
	{
		return;		// 何もせずに処理を終了
	}

	if (IsAllMessageFinished())		// 全ての文章が表示されている
	{
		return;		// 何もせずに処理を終了
	}

	const std::string& message = messageMatrix[currentMessage];		// 現在の文章を設定

	std::string displayText = message.substr(0, displayPosition);	// 文章から表示する部分を抜き出す

	DrawFormatStringToHandleAlign(x, y, align, color, fontHandle, displayText.c_str());		// 文章を表示

	if (IsCurrentMessageFinished())		// 現在の文章が最後まで表示されているなら
	{
		DrawGraph(GameWindowWidth / 2, y + 50 + arrowHeight, imageDownArrow, TRUE);		// 下向きの矢印を描画

		/*if (GameDebug >= 2)
		{
			DrawFormatStringToHandleAlign(GameWindowWidth / 2, y + 50 + arrowHeight, FAlign_AllCenter, Color_Green, KHDot_20_1, "Arrow height : %d", arrowHeight);
		}*/
	}

	return;
}

/* --- 文章を次に進めるメソッド --- */
void TextPrinter::AdvanceText()
{
	if (IsAllMessageFinished())		// 全ての文章が表示されているなら
	{
		return;		// 何もせずに処理を終了
	}

	const std::string& message = messageMatrix[currentMessage];		// 現在の文章を取得

	if (IsCurrentMessageFinished())		// 現在の文章が最後まで表示されている(文字送りが終了しているなら)
	{
		ChangeText();	// 次の文章を設定
	}
	else
	{
		SkipScroll(message);	// 文字送りを飛ばす
	}

	return;
}

/* --- 文字送りを飛ばすメソッド --- */
void TextPrinter::SkipScroll(const std::string& message)
{
	displayPosition = message.size();	// 現在の文章yを最後まで表示する

	return;
}

/* --- 文章を変えるメソッド --- */
void TextPrinter::ChangeText()
{
	currentMessage++;	// 次の文章にする

	if (IsAllMessageFinished() != true)		// 全ての文章を表示していない(次の文章が存在する)
	{
		displayPosition = 0;	// 表示する位置を最初に戻す

		scrollTimer = 0;	// タイマーをリセット
	}

	return;
}

/* --- 下向き矢印のを更新するメソッド --- */
void TextPrinter::UpdateDownArrow()
{
	if (arrowTimer >= DownArrowMoveInterval)	// タイマーの値が矢印の動く間隔を超えたなら
	{
		arrowHeight += DownArrowMoveDistance;	// 矢印の高さを1ドット動かす

		if (arrowHeight > DownArrowHeightMax)	// 矢印の高さが最大を超えたら
		{
			arrowHeight = 0;	// 高さを元に戻す
		}

		arrowTimer = 0;		// タイマーをリセット
	}
	else
	{
		arrowTimer++;	// タイマーを加算
	}

	return;
}

/* --- 下向き矢印を動かすメソッド --- */
void TextPrinter::MoveDownArrow()
{
	return;
}

/* --- 現在の文章が最後まで表示されたか --- */
bool TextPrinter::IsCurrentMessageFinished() const
{
	if (IsAllMessageFinished())		// 文章が最後まで表示されている
	{
		return true;	// trueを返す
	}

	if (displayPosition >= messageMatrix[currentMessage].size())	// 表示位置が現在の文章のサイズ以上(現在の文章を)なら
	{
		return true;	// trueを返す
	}

	return false;	// falseを返す
}

/* --- 全ての文章が最後まで表示されたか --- */
bool TextPrinter::IsAllMessageFinished() const
{
	if (messageMatrix.empty() || currentMessage >= messageMatrix.size())	// 文章が空または全て表示されたら
	{
		return true;	// trueを返す
	}

	return false;	// falseを返す
}

/* --- 現在表示されている文章の文章番号を取得するメソッド --- */
int TextPrinter::GetCurrentMessageNumber() const
{
	return (int)currentMessage;		// 現在表示している文章の文章番号をint型で返す
}

/* --- 現在位置の文字のバイトを取得-- - */
size_t TextPrinter::GetCharacterByte(size_t pos) const
{
	if (IsAllMessageFinished())		// 全ての文章が表示されているなら
	{
		return 0;	// 0を返す
	}

	const std::string& message = messageMatrix[currentMessage];		// 現在の文章を取得

	if (pos >= message.size())	// 文字の位置が文章のサイズ以上(最後の文字)なら
	{
		return 0;	// 0を返す
	}

	unsigned char c = static_cast<unsigned char>(message[pos]);		// 現在表示している最後の文字を取得

	if (c <= 0x7F)	// ASCII文字(記号)なら
	{
		return 1;	// 1を返す
	}

	return 2;	// 2を返す
}