#pragma once
/* === 連動ドアのヘッダファイル === */

#include "DxLib.h"
#include "BootGimmick.h"


#define LinkageDoorStateMax	2	// 連動ドアの状態の種類

/* --- 連動ドアギミッククラス(BootGimmickクラスの派生クラス) --- */
class LinkageDoor : public BootGimmick
{
public:
	LinkageDoor(int id, int x, int y, int state, int target);	// コンストラクタ
	~LinkageDoor() override;									// デストラクタ

	int Init() override;					// 連動ドアギミックの初期化メソッド
	void Update(Player* player) override;	// 連動ドアギミックの更新メソッド
	void Draw() override;					// 連動ドアギミックの描画メソッド

	bool IsGoal() override;		// ゴール判定のメソッド(このギミックでは使用しない)
};