/* === マップ関連の処理のソースファイル === */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Map.h"
#include "GameManager.h"
#include "Font.h"
#include "Color.h"
#include "Geometry.h"


/* --- コンストラクタ --- */
Map::Map()
{
    tileNumberX = 0;            // マップの横方向のタイル数の初期化
    tileNumberY = 0;            // マップの縦方向のタイル数の初期化
    width = 0;                  // マップの横幅の初期化
    height = 0;                 // マップの縦幅の初期化

    for (int i = 0; i < TileSetDivNum; i++)
    {
        passableTileImage[i] = -1;     // タイルセットの画像ハンドルの配列の初期化
        impassableTileImage[i] = -1;   // タイルセットの画像ハンドルの配列の初期化
    }

    /* +++ マップデータの初期化 +++ */
    for (int y = 0; y < MapHeight; y++)
    {
        for (int x = 0; x < MapWidth; x++)
        {
            mapData[y][x] = 0;
        }
    }
}

/* --- デストラクタ --- */
Map::~Map()
{
    /* +++ タイルセットの画像ハンドルを削除 +++ */
    for (int i = 0; i < TileSetDivNum; i++)
    {
        /* +++ 通行可能タイルセットの画像ハンドルを削除 +++ */
        if (passableTileImage[i] != -1)
        {
            DeleteGraph(passableTileImage[i]);
        }

        /* +++ 通行不可タイルセットの画像ハンドルを削除 +++ */
        if (impassableTileImage[i] != -1)
        {
            DeleteGraph(impassableTileImage[i]);
        }
    }
}

/* --- csvファイルからマップデータを読み込むメソッド --- */
int Map::Load(const char* csvPath)
{
    FILE* fp;     // ファイルポインタ

    int y = 0;  // 2次元配列の列番号

    char line[1024];  // csvファイルから読み込んだ文字列を格納する配列

    if (LoadTileImage() == -1)  // タイルセットの画像の読み込みに失敗したら
    {
        return -1;  // -1を返す(読み込み失敗)
    }

    /* +++ csvファイルを読み込みモードで開く +++ */
    if ((fopen_s(&fp, csvPath, "r")) != 0)     // csvファイルへを開けなかったら
    {
        /* +++ メッセージボックスでエラーの発生を報告 +++ */
        MessageBox(
            GetMainWindowHandle(),
            "Cannot open the map csv file.",
            "File Error",
            MB_OK
        );

        return -1;   // -1(読み込み失敗)を返す
    }

    /* +++ csvファイルからデータを1行ずつ読み込む +++ */
    while (fgets(line, sizeof(line), fp) != NULL)   // csvファイルから文字列を読み込める限りループ
    {
        int x = 0;      // 2次元配列の行番号
        char* token;    // 部分文字列を格納するポインタ
        char* context;  // トークンの位置を保持する変数

        /* +++ UTF - 8 BOMがあれば除去する（ファイルの先頭行のみ）+++ */
        if (y == 0 &&
            (unsigned char)line[0] == 0xEF &&
            (unsigned char)line[1] == 0xBB &&
            (unsigned char)line[2] == 0xBF)
        {
            memmove(line, line + 3, strlen(line + 3) + 1);
        }

        line[strcspn(line, "\r\n")] = '\0';     // 改行を削除(文字列の改行までの長さを取得しインデックスとして指定)

        /* +++ 空行は無視 +++ */
        if (line[0] == '\0')
        {
            continue;
        }


        /*　+++ カンマで区切る +++ */
        //* 例：
        //*
        //* 0,0,0,0,0
        //*
        //* ↓
        //*
        //* 0
        //* 0
        //* 0
        //* 0
        //* 0
        context = NULL;             // トークンの位置を初期化
        token = strtok_s(line, ",", &context);  // カンマまでの部分文字列を取得

        /* +++ 部分文字列をマップデータとして格納 +++ */
        while (token != NULL)   // 部分文字列が存在する限りループ
        {
            if (x >= MapWidth)   // x(行番号)がマップの横幅以上なら
            {
                break;  // ループを終了
            }

            mapData[y][x] = atoi(token);    // 部分文字列をマップデータ(整数)として格納

            x++;    // x(行番号)を1加算

            token = strtok_s(NULL, ",", &context);  // 次のカンマまでの部分文字列を取得
        }


        /* +++ 1行目の横幅を決定 +++ */
        if (tileNumberX == 0)
        {
            tileNumberX = x;
        }

        y++;    // y(列番号)を1加算

        if (y >= MapHeight)     // y(列番号)がマップの縦幅以上なら
        {
            break;  // ループを終了
        }
    }


    tileNumberY = y;     // 縦幅を取得

    width = tileNumberX * MapTileSize;     // アップの横幅を計算
    height = tileNumberY * MapTileSize;    // アップの縦幅を計算

    fclose(fp);     // ファイルを閉じる

    return 0;    // 0(読み込み完了)を返す
}

/* --- タイルセットの画像を読み込むメソッド --- */
int Map::LoadTileImage()
{
    if (LoadDivGraph(PathOfPassableTile, TileSetDivNum, TileSetDivX, TileSetDivY, TileSetDivSizeX, TileSetDivSizeY, passableTileImage) == -1)    // 通行可能タイルセットの読み込みに失敗したなら
    {
        /* +++ メッセージボックスでエラーを報告 +++ */
        MessageBox(
            GetMainWindowHandle(),
            "Map.cpp : LoadTileImage() : Failed to load passable tile image.",
            "Load Error",
            MB_OK
        );

        return -1;   // -1(読み込み失敗)を返す
    }

    if (LoadDivGraph(PathOfImpassableTile, TileSetDivNum, TileSetDivX, TileSetDivY, TileSetDivSizeX, TileSetDivSizeY, impassableTileImage) == -1)    // 通行不可タイルセットの読み込みに失敗したなら
    {
        /* +++ メッセージボックスでエラーを報告 +++ */
        MessageBox(
            GetMainWindowHandle(),
            "Map.cpp : LoadTileImage() : Failed to load impassable tile image.",
            "Load Error",
            MB_OK
        );

        return -1;   // -1(読み込み失敗)を返す
    }

    return 0;    // 0(読み込み成功)を返す
}

/* --- マップの描画メソッド --- */
void Map::Draw() const
{
    int x;  // 2次元配列の行番号
    int y;  // 2次元配列の列番号

    /* +++ マップの描画 +++ */
    for (y = 0; y < tileNumberY; y++)
    {
        for (x = 0; x < tileNumberX; x++)
        {
            int tile;   // タイルの値を格納する変数

            int tileFirstDigit;     // タイルデータの1桁目(画像番号)
            int tileSecondDigit;    // タイルデータの2桁目(タイルの種類、1:通行可能、2:通行不可)

            int tileX;  // タイルセット上の横方向野位置
            int tileY;  // タイルセット上の縦方向野位置

            int sourceX;    // タイルセット画像から切り出す横方向の位置
            int sourceY;    // タイルセット画像から切り出す縦方向の位置

            int screenX;    // ゲーム画面上の描画位置のX座標
            int screenY;    // ゲーム画面上の描画位置のY座標


            tile = mapData[y][x];   // マップデータから値を取得

            /* +++ 0を「何もない」として扱う場合 +++ */
            // *
            // * 0番タイルも描画する場合はこのifを削除
            // 
            //if (tile == 0)
            //{
            //    continue;
            //}
               
            tileFirstDigit = tile % 10;     // タイルデータの1桁目を取得
            tileSecondDigit = tile / 10;    // タイルデータの2桁目を取得

            //if (tileFirstDigit >= 9 || tileSecondDigit >= 9)    // タイルデータがデータの範囲(0～8)外なら
            //{
            //    continue;   // 次のデータに移る
            //}

            /* +++ タイルセット上の位置を計算 +++ */
            // * 横4個, tile == 6の場合
            // *
            // * 0  1  2  3
            // * 4  5  6  7
            // * 8  9 10 11
            // * 
            // * tileX = 6 % 4 = 2
            // * tileY = 6 / 4 = 1

            //tileX = tileFirstDigit % TileSetWidth;    // タイルセット上の横方向の位置を算出
            //tileY = tileFirstDigit / TileSetWidth;    // タイルセット上の縦方向の位置を算出


            /* +++ タイルセット画像から切り出す位置の計算 +++ */
            //sourceX = tileX * TileSize;     // タイルセット画像から切り出す横方向の位置を算出
            //sourceY = tileY * TileSize;     // タイルセット画像から切り出す縦方向の位置を算出


            /* +++ ゲーム画面上の描画位置の計算 +++ */
            screenX = x * MapTileSize;     // 画面上の描画位置のX座標
            screenY = y * MapTileSize;     // 画面上の描画位置Yの座標

            /* +++ タイルの種類に応じて描画 +++ */
            switch(tileSecondDigit)
            {
            case 1:
                /* +++ 通行可能タイルなら +++ */
                DrawExtendGraph(screenX, screenY, screenX + MapTileSize,screenY + MapTileSize, passableTileImage[tileFirstDigit], TRUE);     // 通行可能タイルセットからタイルチップを選択して描画
                break;
            case 2:
                /* +++ 通行不可タイルなら +++ */

                DrawExtendGraph(screenX, screenY, screenX + MapTileSize, screenY + MapTileSize, impassableTileImage[tileFirstDigit], TRUE);   // 通行不可タイルセットからタイルチップを選択して描画
                break;
            default:
                break;
            }

            if (GameDebug >= 3)
            {
                DrawRect(GetRect(screenX, screenY, screenX + MapTileSize, screenY + MapTileSize), Color_LightGreen, false, 1);
                DrawFormatStringToHandleAlign(screenX + MapTileSize / 2, screenY + MapTileSize / 2, FAlign_AllCenter, Color_LightGreen, KHDot_20_1, "%d", tile);
            }
        }
    }
}

/* --- マップ上の引数で渡した要素のタイルを取得するメソッド --- */
int Map::GetTile(int x, int y) const
{
    if (x < 0 || x >= tileNumberX || y < 0 || y >= tileNumberY)    // 引数で受け取った位置がマップの範囲外なら
    {
        return -1;  // -1を返す
    }

    return mapData[y][x];   // マップデータの該当の位置のデータを返す
}

/* --- マップ上の引数で渡した要素のタイルを取得するメソッド(引数がPOINT型) -- - */
int Map::GetTile(POINT position) const
{
    if (position.x < 0 || position.x >= tileNumberX || position.y < 0 || position.y >= tileNumberY)    // 引数で受け取った位置がマップの範囲外なら
    {
        return -1;  // -1を返す
    }

    return mapData[position.y][position.x];   // マップデータの該当の位置のデータを返す
}

/* --- 引数で渡した座標を有するタイルを取得するメソッド-- - */
int Map::GetCollisionTile(int x, int y) const
{
    if (x < 0 || x >= width || y < 0 || y >= height)    // 引数で受け取った位置がマップの範囲外なら
    {
        return -1;  // -1を返す
    }

    int i = 0;  // マップデータの2次元配列の列番号
    int j = 0;  // マップデータの2次元配列の行番号

    /* +++ 引数のX座標が属するタイルの行番号を取得 +++ */
    // 
    // タイルの横幅を加算していき、初めて引数のX座標を超えた時の番号を記録する
    // 例) xより小さい<-| |->xより大きい
    //      [0][1][2][3][4][5][6][7][8]...
    //                   x
    // 
    //      ->4番目のタイル
    while (j * MapTileSize < x)    // タイルの横幅が引数のX座標を超えるまで
    {
        j++;    // 行番号を加算
    }

    /* +++ 引数のY座標が属するタイルの列番号を取得 +++ */
    while (i * MapTileSize < y)    // タイルの縦幅が引数のY座標を超えるまで
    {
        i++;    // 列番号を加算
    }

    return mapData[i][j];   // マップデータの該当の位置のデータを返す
}

/* --- 引数で渡した座標を有するタイルを取得するメソッド(引数がPOINT型) -- - */
int Map::GetCollisionTile(POINT position) const
{
    if (position.x < 0 || position.x >= width || position.y < 0 || position.y >= height)    // 引数で受け取った位置がマップの範囲外なら
    {
        if (GameDebug >= 2)
        {
            DrawFormatStringToHandleAlign(GameWindowWidth - 300, GameWindowHeight / 2 - 200, FAlign_AllCenter, Color_LightBlue, KHDot_20_1, "position.x : %d", position.x);
            DrawFormatStringToHandleAlign(GameWindowWidth - 300, GameWindowHeight / 2 - 150, FAlign_AllCenter, Color_LightBlue, KHDot_20_1, "map tileNumberX : %d", tileNumberX);
            DrawFormatStringToHandleAlign(GameWindowWidth - 300, GameWindowHeight / 2 - 100, FAlign_AllCenter, Color_Green, KHDot_20_1, "position.y : %d", position.y);
            DrawFormatStringToHandleAlign(GameWindowWidth - 300, GameWindowHeight / 2 - 50, FAlign_AllCenter, Color_Green, KHDot_20_1, "map tileNumberY : %d", tileNumberY);
            DrawFormatStringToHandleAlign(GameWindowWidth - 300, GameWindowHeight / 2, FAlign_AllCenter, Color_Yellow, KHDot_30_1, "Next positon is out of map.");
        }

        return -1;  // -1を返す
    }

    int i = 0;  // マップデータの2次元配列の列番号
    int j = 0;  // マップデータの2次元配列の行番号

    /* +++ 引数のX座標が属するタイルの行番号を取得 +++ */
    while (j * MapTileSize < position.x)   // タイルの横幅が引数のX座標を超えるまで
    {
        j++;    // 行番号を加算
    }

    j--;

    if (j < 0)
    {
        j = 0;
    }

    /* +++ 引数のY座標が属するタイルの列番号を取得 +++ */
    while (i * MapTileSize < position.y)   // タイルの縦幅が引数のY座標を超えるまで
    {
        i++;    // 列番号を加算
    }

    i--;

    if (i < 0)
    {
        i = 0;
    }

    if (GameDebug >= 2)
    {
        DrawFormatStringToHandleAlign(GameWindowWidth - 300, GameWindowHeight / 2, FAlign_AllCenter, Color_Yellow, KHDot_30_1, "Map data : %d.", mapData[i][j]);
    }

    

    return mapData[i][j];   // マップデータの該当の位置のデータを返す
}

/* --- マップの横幅を取得するメソッド --- */
int Map::GetWidth() const
{
    return width;   // マップの横幅を返す
}

/* --- マップの縦幅を取得するメソッド --- */
int Map::GetHeight() const
{
    return height;  // マップの縦幅を返す
}

/* --- 引数で渡した位置のタイルが通行可能かを判定するメソッド-- - */
bool Map::IsPassable(POINT position)
{
    int mapData;    // 取得するマップデータ

    mapData = GetCollisionTile(position);  // マップデータを取得

    if (mapData == -1)  // マップデータの取得に失敗したら
    {
        return false;   // false(進行不可)を返す
    }

    if (mapData / 10 == 1)     // 引数の位置が通行可能なら
    {
        return true;    // true(通行可能)を返す
    }

    return false;   // false(通行不可)を返す
}

/* --- 引数で渡した位置にタイルがあるか判定するメソッド --- */
bool Map::IsThereTile(POINT position)
{
    if (GetCollisionTile(position) == HollowTile)   // 引数の位置が空洞なら
    {
        return false;   // false(タイルなし)を返す
    }

    return true;    // true(タイルあり)を返す
}