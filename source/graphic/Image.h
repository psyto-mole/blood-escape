#pragma once
/* === 画像処理のヘッダファイル === */

#include "DxLib.h"


/* +++ マップのタイルセットの画像パス +++ */
#define PathOfPassableTile		".\\image\\MapTile10_96x96.png"		// 通行可能タイルの画像のパス
#define PathOfImpassableTile	".\\image\\MapTile20_96x96.png"		// 通行不可タイルの画像のパス
#define TileSetDivX			3										// タイルセットの横方向の分割数
#define TileSetDivY			3										// タイルセットの縦方向の分割数
#define TileSetDivNum		9										// タイルセットの分割数
#define TileSetDivSizeX		32										// タイルセットの分割後の横方向のサイズ
#define TileSetDivSizeY		32										// タイルセットの分割後の縦方向のサイズ


/* === ギミックの画像パス === */
/* +++ 祭壇の画像パス +++ */
#define PathOfAltarImage1	".\\image\\Altar1_32x32.png"
#define PathOfAltarImage2	".\\image\\Altar2_32x32.png"

/* +++ 包帯の画像パス +++ */
#define PathOfBandageImage	".\\image\\Bandage_32x32.png"

/* +++ 輸血パックの画像パス +++ */
#define PathOfBloodPackImage	".\\image\\BloodPack_32x32.png"

/* +++ ドアの画像パス +++ */
#define PathOfDoorImage1	".\\image\\Door1_32x32.png"
#define PathOfDoorImage2	".\\image\\Door2_32x32.png"

/* +++ 針床の画像パス +++ */
#define PathOfNeedleFloorImage1	".\\image\\NeedleFloor1_32x32.png"
#define PathOfNeedleFloorImage2	".\\image\\NeedleFloor2_32x32.png"

/* +++ スイッチの画像パス +++ */
#define PathOfSwitchImage1	".\\image\\Switch1_32x32.png"
#define PathOfSwitchImage2	".\\image\\Switch2_32x32.png"

/* +++ 透明床の画像パス +++ */
#define PathOfTransparentFloorImage1	".\\image\\TransparentFloor1_32x32.png"
#define PathOfTransparentFloorImage2	".\\image\\TransparentFloor2_32x32.png"


/* === チュートリアルシーン === */
/* +++ ゲームマスターのアニメーション +++ */
#define GameMasterAnimationPath		".\\image\\GameMaster_96x96.png"
#define GameMasterAnimationDivX		2
#define GameMasterAnimationDivY		2
#define GameMasterAnimationDivNum	4
#define GameMasterAnimationSizeX	48
#define GameMasterAnimationSizeY	48

/* +++ 文字送りの矢印 +++ */
#define PathOfTextScrollArrow	".\\image\\Arrow_Down_32x32.png"

extern int imageDownArrow;	// 文字送りの際に表示する下向きの矢印の画像ハンドル


/* === プレイヤー === */
/* +++ プレイヤーのアニメーション +++ */
#define PlayerAnimationPath			".\\image\\Player_96x96.png"
#define PlayerAnimationDivX			3
#define PlayerAnimationDivY			3
#define PlayerAnimationDivNum		9
#define PlayerAnimationSizeX		32
#define PlayerAnimationSizeY		32
#define PlayerAnimationDrawWidth	48
#define PlayerAnimationDrawHeight	48

/* +++ プレイヤーのUI +++ */
#define PathOfBleedingUI	".\\image\\Bleeding_32x32.png"


/* === メニューで使用する画像 === */
/* +++ 操作方法 +++ */
#define PathOfImageKeyE		".\\image\\Key_E_32x32.png"
#define PathOfImageKeyQ		".\\image\\Key_Q_32x32.png"
#define PathOfImageKeyW		".\\image\\Key_W_32x32.png"
#define PathOfImageKeyA		".\\image\\Key_A_32x32.png"
#define PathOfImageKeyS		".\\image\\Key_S_32x32.png"
#define PathOfImageKeyD		".\\image\\Key_D_32x32.png"
#define PathOfImageKeyUp	".\\image\\Key_Up_32x32.png"
#define PathOfImageKeyDown	".\\image\\Key_Down_32x32.png"
#define PathOfImageKeyRight	".\\image\\Key_Right_32x32.png"
#define PathOfImageKeyLeft	".\\image\\Key_Left_32x32.png"

extern int imageKeyE;		// Eキーの画像ハンドル
extern int imageKeyQ;		// Qキーの画像ハンドル
extern int imageKeyW;		// Wキーの画像ハンドル
extern int imageKeyA;		// Aキーの画像ハンドル
extern int imageKeyS;		// Sキーの画像ハンドル
extern int imageKeyD;		// Dキーの画像ハンドル
extern int imageKeyUp;		// 上キーの画像ハンドル
extern int imageKeyDown;	// 下キーの画像ハンドル
extern int imageKeyRight;	// 右キーの画像ハンドル
extern int imageKeyLeft;	// 左キーの画像ハンドル


/* --- 描画の向きの列挙型 --- */
enum class DrawFlip
{
	None,				// 反転なし
	Flip_Vertically,	// 上下反転
	Flip_Horizontally,	// 左右反転
	Flip_All			// 上下左右反転
};

/* --- 描画の基準点の列挙型 --- */
enum class DrawPivot
{
	Center,			// 中心
	Left,			// 左側
	Right,			// 右側
	UpperLeft,		// 左上
	UpperCenter,	// 上側中央
	UpperRight,		// 右上
	BottomLeft,		// 左下
	BottomCenter,	// 下側中央
	BottomRight		// 右下
};


extern int Image_Init(void);	// 画像の初期化関数
extern void Image_End(void);	// 画像の終了処を行う理関数

extern void DrawGraphOnPoint(POINT center, int width, int height, int imageHandle, int transFlag);													// 画像を中心座標に基づき描画
extern void DrawTurnGraphOnPoint(POINT center, int width, int height, int imageHandle, int transFlag);												// 画像を中心座標に基づき反転して描画
extern void DrawExtendGraphOnPoint(POINT center, int width, int height, int imageHandle, int transFlag);											// 画像を中心座標をもとに拡大・縮小描画する関数
extern void DrawExtendGraphWithFlip(POINT center, int width, int height, DrawFlip flip, int imageHandle, int transFlag);							// 画像を向きを反映して拡大・縮小して描画する関数
extern void DrawExtendGraphWithPivotAndFlip(POINT center, int width, int height, DrawFlip flip, DrawPivot pivot, int imageHandle, int transFlag);	// ピボットと向きを反映して画像を拡大・縮小して描画する関数
