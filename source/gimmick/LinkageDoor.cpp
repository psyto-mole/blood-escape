/* === 連動ドアのソースファイル === */

#include "LinkageDoor.h"
#include "GameManager.h"
#include "Geometry.h"
#include "Color.h"
#include "Font.h"
#include "Image.h"
#include "Sound.h"


/* --- コンストラクタ --- */
LinkageDoor::LinkageDoor(int id, int x, int y, int state, int target) : BootGimmick(id, x, y, state, target)
{
	gimmickType = GimmickType::LinkageDoor;		// ギミックの種類を「連動ドアギミック」に設定

	maxState = LinkageDoorStateMax;		// 最後の状態を設定
}

/* --- デストラクタ --- */
LinkageDoor::~LinkageDoor()
{
}

/* --- 連動ドアギミックの初期化メソッド --- */
int LinkageDoor::Init()
{
	gimmickImage[0] = LoadGraph(PathOfLinkageDoorImage1);	// 状態1の時の画像の読み込み・ハンドル取得
	gimmickImage[1] = LoadGraph(PathOfLinkageDoorImage2);	// 状態2の時の画像の読み込み・ハンドル取得

	if (gimmickImage[0] == -1 || gimmickImage[1] == -1)		// 読み込めていない画像があるなら
	{
		/* +++ エラーメッセージの表示 +++ */
		MessageBox(
			GetMainWindowHandle(),
			"Door.cpp: Can not load LinkageDoor's image.",
			"Image Error",
			MB_OK
		);

		return -1;	// -1を返す(初期化失敗)
	}

	return 0;
}

/* --- 連動ドアギミックの更新メソッド --- */
void LinkageDoor::Update(Player* player)
{
	if (gimmickState == maxState)	// 連動ドアが最後の状態(開門済み)なら
	{
		if (isActive)	// 連動ドアが起動状態なら
		{
			Inactivate();	// 連動ドアを停止状態にする
		}

		isPassable = true;	// 通行可能にする

		return;		// 処理を終了
	}

	if (isActive)	// 連動ドアが起動しているなら
	{
		SetGimmickState(maxState);	// 連動ドアを最後の状態にする

		//Inactivate();	// 連動ドアを停止する

		Sound_Play(SE_Door);	// 連動ドアのSEを再生
	}

	return;
}

/* --- 連動ドアギミックの描画メソッド --- */
void LinkageDoor::Draw()
{
	POINT drawPoint = GetPoint(positionX, positionY);	// 描画する座標をPOINT型で取得

	/* +++ 状態に応じて連動ドアを描画する +++ */
	switch (gimmickState)
	{
	case 1:
		/* +++ 状態1なら +++*/

		DrawExtendGraphOnPoint(drawPoint, GimmickSize, GimmickSize, gimmickImage[0], TRUE);		// 状態1で描画
		break;
	case 2:
		/* +++ 状態2なら +++ */

		DrawExtendGraphOnPoint(drawPoint, GimmickSize, GimmickSize, gimmickImage[1], TRUE);		// 状態2で描画
		break;
	}

	if (GameDebug >= 2)
	{
		DrawFormatStringToHandleAlign(positionX, positionY, FAlign_AllCenter, Color_LightGreen, KHDot_20_1, "%d", gimmickID);
	}

	return;
}

/* --- ゴール判定のメソッド(このギミックでは使用しない) --- */
bool LinkageDoor::IsGoal()
{
	return false;
}