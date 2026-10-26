#pragma once
/* +++ ゲームマスター関連の処理のヘッダファイル +++ */

#include "DxLib.h"
#include "Image.h"


#define AnimationSwitchingProbability	4	// アニメーションが切り換わる確率(1～100, 1が最低, 100が最高)

/* --- ゲームマスターのクラス --- */
class GameMaster
{
private:
	int animationHandle[GameMasterAnimationDivNum];		// ゲームマスターのアニメーションの画像ハンドルを格納する配列
	int drawImage;										// 描画する画像の配列における要素番号

	POINT position;		// ゲームマスターを描画する位置
public:
	GameMaster();	// コンストラクタ
	~GameMaster();	// デストラクタ

	int Init();		// ゲームマスターの初期化メソッド
	void Update();	// ゲームマスターの更新メソッド
	void Draw();	// ゲームマスターの描画メソッド
	void End();		// ゲームマスターの終了メソッド

	void SetDrawImage(int imageIndexNumber);	// 描画する画像を指定するメソッド
};