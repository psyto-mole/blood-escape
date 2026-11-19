/* === 画像処理のソースファイル === */

#include "Image.h"


int imageDownArrow;		// 文字送りの際に表示する下向きの矢印の画像ハンドル

int imageKeyE;		// Eキーの画像ハンドル
int imageKeyQ;		// Qキーの画像ハンドル
int imageKeyW;		// Wキーの画像ハンドル
int imageKeyA;		// Aキーの画像ハンドル
int imageKeyS;		// Sキーの画像ハンドル
int imageKeyD;		// Dキーの画像ハンドル
int imageKeyUp;		// 上キーの画像ハンドル
int imageKeyDown;	// 下キーの画像ハンドル
int imageKeyRight;	// 右キーの画像ハンドル
int imageKeyLeft;	// 左キーの画像ハンドル

/* --- 画像の初期化関数 --- */
int Image_Init(void)
{
	imageDownArrow = LoadGraph(PathOfTextScrollArrow);	// 文字送りの際の下向き矢印の画像の読み込み・ハンドル取得

	imageKeyE = LoadGraph(PathOfImageKeyE);				// Eキーの画像の読み込み・ハンドル取得
	imageKeyQ = LoadGraph(PathOfImageKeyQ);				// Qキーの画像の読み込み・ハンドル取得
	imageKeyW = LoadGraph(PathOfImageKeyW);				// Wキーの画像の読み込み・ハンドル取得
	imageKeyA = LoadGraph(PathOfImageKeyA);				// Aキーの画像の読み込み・ハンドル取得
	imageKeyS = LoadGraph(PathOfImageKeyS);				// Sキーの画像の読み込み・ハンドル取得
	imageKeyD = LoadGraph(PathOfImageKeyD);				// Dキーの画像の読み込み・ハンドル取得
	imageKeyUp = LoadGraph(PathOfImageKeyUp);			// 上キーの画像の読み込み・ハンドル取得
	imageKeyDown = LoadGraph(PathOfImageKeyDown);		// 下キーの画像の読み込み・ハンドル取得
	imageKeyRight = LoadGraph(PathOfImageKeyRight);		// 右キーの画像の読み込み・ハンドル取得
	imageKeyLeft = LoadGraph(PathOfImageKeyLeft);		// 左キーの画像の読み込み・ハンドル取得


	if (imageDownArrow == -1)	// 文字送りの下向き矢印の画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of Down Arrow",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyE == -1)	// Eキーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key E",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyQ == -1)	// Qキーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key Q",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyW == -1)	// Wキーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key W",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyA == -1)	// Aキーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key A",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyS == -1)	// Sキーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key S",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyD == -1)	// Dキーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key D",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyUp == -1)	// 上キーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key Up",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyDown == -1)	// 下キーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key Down",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyRight == -1)	// 右キーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key Right",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	if (imageKeyLeft == -1)	// 左キーの画像の読み込みに失敗したら
	{
		// エラーメッセージの表示
		MessageBox(
			GetMainWindowHandle(),
			"Image.cpp : Init() : Failed load image of key Left",
			"Load Error",
			MB_OK
		);

		return -1;	// エラーで終了(-1を返す)
	}

	return 0;	// 正常終了(0を返す)
}

/* --- 画像の終了処を行う理関数 --- */
void Image_End()
{
	DeleteGraph(imageDownArrow);	// Aキー画像の削除(メモリの解放)

	DeleteGraph(imageKeyE);			// Eキー画像の削除(メモリの解放)
	DeleteGraph(imageKeyQ);			// Qキー画像の削除(メモリの解放)
	DeleteGraph(imageKeyW);			// Wキー画像の削除(メモリの解放)
	DeleteGraph(imageKeyA);			// Aキー画像の削除(メモリの解放)
	DeleteGraph(imageKeyS);			// Sキー画像の削除(メモリの解放)
	DeleteGraph(imageKeyD);			// Dキー画像の削除(メモリの解放)
	DeleteGraph(imageKeyUp);		// 上キー画像の削除(メモリの解放)
	DeleteGraph(imageKeyDown);		// 下キー画像の削除(メモリの解放)
	DeleteGraph(imageKeyRight);		// 右キー画像の削除(メモリの解放)
	DeleteGraph(imageKeyLeft);		// 左キー画像の削除(メモリの解放)

	return;
}

/* --- 画像を中心座標に基づき描画 --- */
void DrawGraphOnPoint(POINT center, int width, int height, int imageHandle, int transFlag)
{
	int upperLeftX, upperLeftY;		// 画像の左上の座標

	upperLeftX = center.x - (width / 2);	// 画像の左上のX座標を計算
	upperLeftY = center.y - (height / 2);	// 画像の左上のY座標を計算

	DrawGraph(upperLeftX, upperLeftY, imageHandle, transFlag);	// 画像を描画

	return;
}

/* --- 画像を中心座標に基づき反転して描画-- - */
void DrawTurnGraphOnPoint(POINT center, int width, int height, int imageHandle, int transFlag)
{
	int upperLeftX, upperLeftY;		// 画像の左上の座標

	upperLeftX = center.x - (width / 2);	// 画像の左上のX座標を計算
	upperLeftY = center.y - (height / 2);	// 画像の左上のY座標を計算

	DrawTurnGraph(upperLeftX, upperLeftY, imageHandle, transFlag);	// 画像を左右反転して描画

	return;
}

/* --- 画像を中心座標をもとに拡大・縮小描画する関数-- - */
void DrawExtendGraphOnPoint(POINT center, int width, int height, int imageHandle, int transFlag)
{
	int upperLeftX, upperLeftY;		// 画像の左上の座標
	int lowerRightX, lowerRightY;	// 画像の右下の座標

	upperLeftX = center.x - (width / 2);	// 画像の左上のX座標を計算
	upperLeftY = center.y - (height / 2);	// 画像の左上のY座標を計算

	lowerRightX = center.x + (width / 2) + 1;	// 画像の右下のX座標を計算
	lowerRightY = center.y + (height / 2) + 1;	// 画像の右下のY座標を計算

	DrawExtendGraph(upperLeftX, upperLeftY, lowerRightX, lowerRightY, imageHandle, transFlag);	// 画像を描画(拡大縮小に対応)

	return;
}

/* --- 画像を向きを反映して拡大・縮小して描画する関数 --- */
void DrawExtendGraphWithFlip(POINT center, int width, int height, DrawFlip flip, int imageHandle, int transFlag)
{
	int top, bottom, left, right;	// 左上、右下のXY座標

	/* +++ 描画の向きに応じて処理を変える +++ */
	switch (flip)
	{
	case DrawFlip::None:
		/* +++ 反転なしの場合 +++ */

		/* +++ 描画位置を設定 +++ */
		left = center.x - width / 2;
		top = center.y - height / 2;
		right = center.x + width / 2 + 1;
		bottom = center.y + height / 2 + 1;
		break;
	case DrawFlip::Flip_Vertically:
		/* +++ 上下反転の場合 +++ */

		/* +++ 上下反転した描画位置を設定 +++ */
		left = center.x - width / 2;
		top = center.y + height / 2;
		right = center.x + width / 2 + 1;
		bottom = center.y - height / 2 + 1;
		break;
	case DrawFlip::Flip_Horizontally:
		/* +++ 左右反転の場合 +++ */

		/* +++ 左右反転した描画位置を設定 +++ */
		left = center.x + width / 2;
		top = center.y - height / 2;
		right = center.x - width / 2 + 1;
		bottom = center.y + height / 2 + 1;
		break;
	case DrawFlip::Flip_All:
		/* +++ 上下左右反転の場合 +++ */

		/* +++ 上下左右反転した描画位置を設定 +++ */
		left = center.x + width / 2;
		top = center.y + height / 2;
		right = center.x - width / 2 + 1;
		bottom = center.y - height / 2 + 1;
		break;
	default:
		left = center.x - width / 2;
		top = center.y - height / 2;
		right = center.x + width / 2 + 1;
		bottom = center.y + height / 2 + 1;
		break;
	}

	DrawExtendGraph(left, top, right, bottom, imageHandle, transFlag);	// 画像を描画

	return;
}

/* --- ピボットと向きを元に画像を拡大・縮小して描画する関数 --- */
void DrawExtendGraphWithPivotAndFlip(POINT center, int width, int height, DrawFlip flip, DrawPivot pivot, int imageHandle, int transFlag)
{
	POINT newCenter;

	/* +++ ピボット(描画の基準点)に応じて処理を変える +++ */
	switch (pivot)
	{
	case DrawPivot::UpperLeft:
		/* +++ 左上の場合 +++ */

		/* +++ 描画位置を右下にずらす +++ */
		newCenter.x = center.x + width / 2;
		newCenter.y = center.y + height / 2;
		break;
	case DrawPivot::UpperCenter:
		/* +++ 上側中央の場合 +++ */

		/* +++ 描画位置を下にずらす +++ */
		newCenter.x = center.x;
		newCenter.y = center.y + height / 2;
		break;
	case DrawPivot::UpperRight:
		/* +++ 右上の場合 +++ */

		/* +++ 描画位置を左下にずらす +++ */
		newCenter.x = center.x - width / 2;
		newCenter.y = center.y + height / 2;
		break;
	case DrawPivot::Left:
		/* +++ 左の場合 +++ */

		/* +++ 描画位置を右にずらす +++ */
		newCenter.x = center.x + width / 2;
		newCenter.y = center.y;
		break;
	case DrawPivot::Center:
		/* +++ 中央の場合 +++ */

		/* +++ 描画位置の変更なし +++ */
		newCenter.x = center.x;
		newCenter.y = center.y;
		break;
	case DrawPivot::Right:
		/* +++ 右の場合 +++ */

		/* +++ 描画位置を左にずらす +++ */
		newCenter.x = center.x - width / 2;
		newCenter.y = center.y;
		break;
	case DrawPivot::BottomLeft:
		/* +++ 左下の場合 +++ */

		/* +++ 描画位置を右上にずらす +++ */
		newCenter.x = center.x + width / 2;
		newCenter.y = center.y - height / 2;
		break;
	case DrawPivot::BottomCenter:
		/* +++ 下側中央の場合 +++ */

		/* +++ 描画位置を上にずらす +++ */
		newCenter.x = center.x;
		newCenter.y = center.y - height / 2;
		break;
	case DrawPivot::BottomRight:
		/* +++ 右下の場合 +++ */

		/* +++ 描画位置を左上にずらす +++ */
		newCenter.x = center.x - width / 2;
		newCenter.y = center.y - height / 2;
		break;
	default:
		newCenter.x = center.x;
		newCenter.y = center.y;
		break;
	}

	DrawExtendGraphWithFlip(newCenter, width, height, flip, imageHandle, transFlag);	// 画像を反転を反映して描画

	return;
}