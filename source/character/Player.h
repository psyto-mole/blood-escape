#pragma once
/* === プレイヤークラスのヘッダファイル === */

#include "DxLib.h"
#include "Character.h"
#include "PlayerUI.h"
#include "Image.h"

class Map;
class GimmickManager;


#define PlayerMaxHP	500		// プレイヤーの最大HP
#define PlayerSpeed	5		// プレイヤーの移動速度

#define DamageOfSelfHarm	10	// 自傷のダメージ
//#define BleedingInterval	10	// 出血ダメージの間隔

/* --- プレイヤークラス(Characterクラスの派生クラス) --- */
class Player : public Character
{
protected:
	int inputVector;			// プレイヤーの入力方向を格納する変数
	int pastFacingDirection;	// プレイヤーが前に向いていた向き

	int playerAnimation[PlayerAnimationDivNum];		// プレイヤーのアニメーションの画像ハンドルの配列

	//int bleedingElapseFrame;	// 出血中の経過時間

	bool isBleeding;	// 出血状態

	RECT interactCollider;	// インタラクトの判定

	PlayerUI playerUI;	// プレイヤーキャラクターのUI

public:
	Player();	// コンストラクタ

	int Init(POINT startPosition) override;									// プレイヤーの初期化メソッド
	void Update(Map* mapManager, GimmickManager* gimmickManager) override;	// プレイヤーの更新メソッド
	void Draw() override;													// プレイヤーの描画メソッド
	void End() override;													// プレイヤーの終了メソッド

	void MovePlayer(Map* mapManager, GimmickManager* gimmickManager);	// プレイヤーの移動メソッド

	void InteractGimmick(GimmickManager* gimmickManager, int gimmickID);	// インタラクト(通常ギミックを操作する)メソッド
	void SelfHarm(GimmickManager* gimmickManager, int gimmickID);			// 自傷(出血ギミックを操作する)メソッド

	void ProcessBleeding();			// 出血の処理メソッド
	void SetBleedingTrue();			// 出血状態にするメソッド
	void SetBleedingFalse();		// 出血状態を解除するメソッド
	void TakeDamage(int value);		// 被ダメージのメソッド
	void Transfusion(int value);	// 輸血メソッド

	void Falling();		// 落下のメソッド

	bool IsGameOver();	// ゲームオーバーの判定メソッド

private:
	void PlayerAnimation();		// プレイヤーのアニメーションメソッド

	RECT GenerateInteractCollision();	// プレイヤーのインタラクト判定の生成メソッド
	void DrawInteractCollision();		// プレイヤーのインタラクト判定の描画メソッド
};