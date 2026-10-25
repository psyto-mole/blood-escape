#pragma once
/* +++ プレイヤーキャラクターのUIのヘッダファイル +++ */

#include "DxLib.h"


/* --- プレイヤーのUIのクラス --- */
class PlayerUI
{
private:
	int bleedingUIImage;	// 出血状態のUIの画像ハンドル

	RECT maxHPBar;	// 最大HPバーの矩形
	RECT hpBar;		// HPバーの矩形

public:
	PlayerUI();		// コンストラクタ
	~PlayerUI();	// デストラクタ

	int Init();		// プレイヤーキャラクターのUIの初期化メソッド
	void Update();	// プレイヤーキャラクターのUIの更新メソッド
	void Draw();	// プレイヤーキャラクターのUIの描画ソッド
};