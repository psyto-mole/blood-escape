/* +++ プレイヤーキャラクターのUIのソースファイル +++ */

#include "PlayerUI.h"
#include "GameManager.h"
#include "Geometry.h"
#include "Font.h"
#include "Color.h"
#include "Image.h"
#include "RectParameter.h"
#include "Message.h"


/* --- コンストラクタ --- */
PlayerUI::PlayerUI()
{

}

/* --- デストラクタ --- */
PlayerUI::~PlayerUI()
{

}

/* --- プレイヤーキャラクターのUIの初期化メソッド --- */
int PlayerUI::Init()
{
	hpBarFrame = GetRectOnPoint(PlayerHPBarCenterX, PlayerHPBarCenterY, PlayerHPBarFrameWidth, PlayerHPBarFrameHeight);													// HPバーの外枠の矩形を取得
	hpBarInside = GetRect(PlayerHPBarInsideUpperLeftX, PlayerHPBarInsideUpperLeftY, PlayerHPBarInsideUpperLeftX + PlayerHPBarInsideWidth, PlayerHPBarInsideLowerRightY);	// HPバーの内側の矩形を取得

	bleedingIcon = LoadGraph(PathOfBleedingUI);		// 出血のアイコンの画像を取得

	return 0;
}

/* --- プレイヤーキャラクターのUIの更新メソッド --- */
void PlayerUI::Update(int maxHP, int nowHP)
{
	int hpRatio;	// HPの割合

	hpRatio = (int)(nowHP * PlayerHPBarInsideWidth / maxHP);		// プレイヤーのHPバーの幅を再計算

	/*if (GameDebug >= 2)
	{
		DrawFormatStringToHandleAlign(PlayerHPBarInsideUpperLeftX - 100, PlayerHPBarCenterY + 200, FAlign_AllCenter, Color_LightGreen, KHDot_40_2, "hpRatio : %d", hpRatio);
	}*/

	hpBarInside = GetRect(PlayerHPBarInsideUpperLeftX, PlayerHPBarInsideUpperLeftY, PlayerHPBarInsideUpperLeftX + hpRatio, PlayerHPBarInsideLowerRightY);	// HPバーのサイズを更新

	return;
}

/* --- プレイヤーキャラクターのUIの描画ソッド --- */
void PlayerUI::Draw(bool isBleeding)
{
	DrawFormatStringToHandleAlign(PlayerHPBarInsideUpperLeftX - 100, PlayerHPBarCenterY, FAlign_AllCenter, Color_White, KHDot_50_2, "%s", LabelOfPlayerHPBar);	// HPバーのラベルを描画

	DrawRect(hpBarFrame, Color_Violet, true, 1);	// HPバーの背景を描画
	DrawRect(hpBarFrame, Color_White, false, 2);	// HPバーの外枠を描画
	DrawRect(hpBarInside, Color_Red, true, 1);		// HPバーの内側を描画

	if (isBleeding)		// プレイヤーが出血状態なら
	{
		POINT bleedingIconPosition = GetPoint(PlayerHPBarCenterX + PlayerHPBarFrameWidth / 2 + 100, PlayerHPBarCenterY);	// 出血アイコンを描画する座標を計算

		DrawExtendGraphOnPoint(bleedingIconPosition, 64, 64, bleedingIcon, FALSE);	// 出血アイコンを描画
	}

	/*if (GameDebug >= 2)
	{
		DrawFormatStringToHandleAlign(PlayerHPBarInsideUpperLeftX + 300, PlayerHPBarCenterY + 200, FAlign_AllCenter, Color_LightGreen, KHDot_40_2, "HPBar inside width : %d", PlayerHPBarInsideWidth);
	}*/

	return;
}

/* --- プライヤーキャラクターのUIの終了メソッド --- */
void PlayerUI::End()
{
	DeleteGraph(bleedingIcon);	// 出血のアイコンの画像を破棄

	return;
}