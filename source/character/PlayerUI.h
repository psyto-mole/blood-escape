#pragma once
/* +++ プレイヤーキャラクターのUIのヘッダファイル +++ */

#include "DxLib.h"


/* --- プレイヤーのUIのクラス --- */
class PlayerUI
{
private:
	int bleedingIcon;	// 出血状態のアイコンの画像ハンドル

	RECT hpBarFrame;		// HPバーの外枠
	RECT hpBarInside;		// HPバーの内側

public:
	PlayerUI();		// コンストラクタ
	~PlayerUI();	// デストラクタ

	int Init();							// プレイヤーキャラクターのUIの初期化メソッド
	void Update(int maxHP, int nowHP);	// プレイヤーキャラクターのUIの更新メソッド
	void Draw(bool isBleeding);			// プレイヤーキャラクターのUIの描画ソッド
	void End();							// プライヤーキャラクターのUIの終了メソッド
};