#pragma once
/* === ゲーム中のメッセージ表示を管理するヘッダファイル === */

#include "DxLib.h"


/* --- メッセージの表示パターンの列挙型 --- */
enum MessagePattern
{
	Message1Line,	// メッセージを1行表示
	Message2Line,	// メッセージを2行表示
	Message3Line,	// メッセージを3行表示
	Message4Line	// メッセージを4行表示
};

extern MessagePattern settingMessagePattern;
extern MessagePattern displayMessagePattern;


/* === 汎用 === */
/* +++ 回答文 +++ */
#define ResponseYes	"はい"		// 回答文「はい」
#define ResponseNo	"いいえ"	// 回答文「いいえ」
#define ResponseOK	"OK"		// 回答文「OK」


/* +++ 助詞 +++ */
#define ParticleHA	"は"


/* +++ 条件 +++ */
#define TermsOR	"or"	// 条件「or」


/* +++ 「back」ボタン +++ */
#define BackButtonText	"<< メニューTOP"	// 「戻る」ボタンのテキスト



/* === プレイヤー === */
/* +++ プレイヤーUI +++ */
#define LabelOfPlayerHPBar	"Blood"		// プレイヤーのHPバーのラベル


/* === シーンマネージャ === */
#define FlagStatusTrue		"true"		// 「true」の文字列(デバッグ用)
#define FlagStatusFalse		"false"		// 「false」の文字列(デバッグ用)


/* === メニュー === */
/* +++ メニュータブ +++ */
#define MenuTabText	"メニュー (M)"	// メニュータブのボタンの文字列

/* +++ メニュートップ +++ */
#define OptionMenuWindowOperation	"操作方法"
#define OptionMenuWindowEndGame		"ゲーム終了"
#define OptionMenuWindowCredit		"クレジット"
#define OptionMenuWindowBack		"戻る"

#define DetailMenuWindowOperation	"操作方法を表示します"
#define DetailMenuWindowGameEnd		"ゲームを終了します"
#define DetailMenuWindowCredit		"仕様楽曲などを表示します"
#define DetailMenuWindowBackMenu	"メニューを閉じゲームに戻ります"

/* +++ 操作説明 +++ */
#define DetailInteractKey	"枠内のギミックを操作する"						// インタラクトの説明文
#define DetailSelfHarmKey	"枠内の自傷し血を必要とするギミックを起動する"	// 自傷の説明文
#define DetailMoveKey		"キャラクターの移動に用いる"					// の説明文

/* +++ ゲームの終了 +++ */
#define QuestionGameEnd		"ゲームを終了しますか?"

/* +++ クレジット +++ */
#define MusicUsed		"使用楽曲"
#define MaohDamashi		"魔王魂"
#define SoundEffectLab	"効果音ラボ"
//#define OtoLogic		"OtoLogic"

#define ToolUsed	"使用ツール"
#define DotArt		"DotArt"


/* === タイトル画面 === */
#define StringGameTitle		"Blood Escape"	// ゲームのタイトル
#define StringPressEnter	"Press Enter"	// Press Enterの文字列


/* === ゲームオーバー画面 === */
#define StringGameOver	"Game Over"			// ゲームオーバー画面のタイトル
#define StringRetry		"リトライ"			// 「リトライ」
#define StringBackTitle	"タイトルに戻る"	// 「タイトルに戻る」


/* === クリア画面 === */
#define StringResultMessage	"Congratulation!!"	// お祝いメッセージ