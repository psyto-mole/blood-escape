/* +++ プレイヤーキャラクターのUIのソースファイル +++ */

#include "PlayerUI.h"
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
int PlayerUI::Init(int maxHP)
{
	maxHPBar = GetRect(PlayerHPBarUpperLeftX, PlayerHPBarUpperLeftY, PlayerHPBarUpperLeftX + maxHP + 1, PlayerHPBarLowerRightY);
	hpBar = GetRect(PlayerHPBarUpperLeftX, PlayerHPBarUpperLeftY, PlayerHPBarUpperLeftX + hp + 1, PlayerHPBarLowerRightY);

	bleedingUIImage = LoadGraph(PathOfBleedingUI);

	return 0;
}

/* --- プレイヤーキャラクターのUIの更新メソッド --- */
void PlayerUI::Update(int nowHP)
{
	hpBar = GetRect(PlayerHPBarUpperLeftX, PlayerHPBarUpperLeftY, PlayerHPBarUpperLeftX + hp + 1, PlayerHPBarLowerRightY);	// HPバーのサイズを再定義

	return;
}

/* --- プレイヤーキャラクターのUIの描画ソッド --- */
void PlayerUI::Draw(bool isBleeding)
{
	DrawFormatStringToHandleAlign(							// 「HP/最大HP」を描画
		PlayerHPBarUpperLeftX - 50, PlayerHPBarCenterY,
		FAlign_AllCenter, Color_White, KHDot_30_1,
		"%d/%d", hp, maxHP
	);
	DrawRect(maxHPBar, Color_Purple, true, 1);	// 最大HPを描画
	DrawRect(hpBar, Color_Red, true, 1);		// HPを描画

	return;
}

/* --- プライヤーキャラクターのUIの終了メソッド --- */
void PlayerUI::End()
{
	DeleteGraph(bleedingUIImage);	// 出血のUIの画像を破棄

	return;
}