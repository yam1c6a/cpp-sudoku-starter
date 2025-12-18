/**
 * @file main.cpp
 * @brief Sudoku GUI (C++17 + raylib)
 * @brief 数独GUI（C++17 + raylib）
 *
 * @details
 * - マウスでマスをクリック → セル選択 / Click a cell to select
 * - 数字キー / テンキー → 入力 / Input with number keys / numpad
 * - 0 / Del / Backspace → そのマスを空にする / Clear the selected cell
 *
 * 追加機能 / Extra features:
 * - Hキー：間違っているマスを赤で教えてくれるヒント / Highlight wrong cells in red
 * - Nキー：新しい問題を生成 / Generate a new puzzle
 * - Sキー：解答を全部埋める（答え表示） / Fill with the solution
 *
 * 学べること / What you learn:
 * - 数独ロジック（バックトラック、盤生成、解の一意性チェック） / Sudoku logic (backtracking, generation, uniqueness)
 * - raylib を使ったシンプルな2D GUI / Simple 2D GUI with raylib
 * - 入力処理（マウス / キーボード） / Input handling (mouse/keyboard)
 * - 状態管理（GameState 構造体） / State management (GameState struct)
 */


#include "raylib.h"   // 2D描画・ウィンドウ・入力処理などのライブラリ

#include <array>      // std::array（固定長配列）
#include <vector>     // std::vector（可変長配列）
#include <random>     // std::mt19937 など乱数関連
#include <chrono>     // 時刻を乱数シードに使う
#include <algorithm>  // std::shuffle など
#include <stdexcept>  // std::runtime_error などの例外

/********************************************************
 * Board 型（9x9の数独盤）
 * ------------------------------------------------------
 *  - 9行 × 9列 の int 配列
 *  - 0   → 空
 *  - 1〜9 → 数字
 ********************************************************/
using Board = std::array<std::array<int, 9>, 9>;

/*******************************************************
 * ここから数独ロジック（CLI版でも共通で使えるコア部分）
 *******************************************************/

/********************************************************
 * IsValid()
 * ------------------------------------------------------
 *  指定した位置 (row, col) に num を置けるか判定する。
 *
 *  チェック内容：
 *   1. 同じ行に num がないか
 *   2. 同じ列に num がないか
 *   3. 同じ 3x3 ブロック内に num がないか
 *
 *  どれかに引っかかったら false（置けない）
 *  全部OKなら true（置いてよい）
 ********************************************************/
bool IsValid(const Board &board, int row, int col, int num) {
    // ---------- 1. 行チェック ----------
    // -------- 1. Check row --------
    for (int c = 0; c < 9; ++c) {
        if (board[row][c] == num) {
            return false;
        }
    }

    // ---------- 2. 列チェック ----------
    // -------- 2. Check column --------
    for (int r = 0; r < 9; ++r) {
        if (board[r][col] == num) {
            return false;
        }
    }

    // ---------- 3. 3×3 ブロックチェック ----------
    // -------- 3. Check 3x3 block --------
    // (row, col) が属するブロックの左上の座標を求める。
    int box_r = (row / 3) * 3;
    int box_c = (col / 3) * 3;

    // ブロック内は 3行×3列
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[box_r + r][box_c + c] == num) {
                return false;
            }
        }
    }

    return true;
}

/********************************************************
 * FindEmpty()
 * ------------------------------------------------------
 *  盤面の中から「まだ数字が入っていないマス（=0）」を探す。
 *
 *  見つかったら：
 *   - row, col に座標を入れて true
 *  見つからなかったら：
 *   - false（＝盤面が全て埋まっている → 完成状態）
 ********************************************************/
bool FindEmpty(const Board &board, int &row, int &col) {
    for (row = 0; row < 9; ++row) {
        for (col = 0; col < 9; ++col) {
            if (board[row][col] == 0) {
                // 最初に見つけた空マス
                return true;
            }
        }
    }
    // 1つも 0 がない → 完成
    return false;
}

/********************************************************
 * Solve()
 * ------------------------------------------------------
 *  再帰的バックトラックによるソルバー。
 *
 *  手順：
 *   1. 空きマスを 1 つ探す（FindEmpty）
 *   2. 見つからない → 完成 → true
 *   3. 1〜9 を順に試す
 *   4. IsValid でOKなら仮置き → 再帰呼び出し
 *   5. その先で true が返ればそのまま true
 *   6. ダメだったら戻して（0にして）次の数字を試す
 *   7. 全部ダメなら false
 ********************************************************/
bool Solve(Board &board) {
    int row, col;

    // まだ空いているマス（0のマス）を探す
    if (!FindEmpty(board, row, col)) {
        // 空きマスが無い → 全て埋まっている → 解けている
        return true;
    }

    // 見つかった (row, col) に 1〜9 を順番に試す
    for (int num = 1; num <= 9; ++num) {
        if (IsValid(board, row, col, num)) {
            // ルール上OKなので、いったん num を置いてみる
            board[row][col] = num;

            // 残りのマスも解けるか、再帰的に Solve() に任せる
            if (Solve(board)) {
                // どこかの深さで true（完成）が返されたら、
                // ずっと true を返していく。
                return true;
            }

            // ここまで来る＝この num では解けなかった → 戻す
            board[row][col] = 0;
        }
    }

    // 1〜9 どれを試してもうまくいかなかった → 失敗
    return false;
}

/********************************************************
 * SolveCount()
 * ------------------------------------------------------
 *  解の数を数える関数。
 *
 *  目的：
 *   - パズル生成時に「解が1通りだけか？」をチェックするため
 *
 *  特徴：
 *   - count が limit（通常 2）に到達したら打ち切り
 *     → 「2個見つかった時点で『複数解あり』が確定」
 ********************************************************/
void SolveCount(Board &board, int &count, int limit = 2) {
    // すでに十分な数を見つけていたら、それ以上探索しない
    if (count >= limit) return;

    int row, col;
    if (!FindEmpty(board, row, col)) {
        // 空きマスが無い → 解を１つ発見
        ++count;
        return;
    }

    // 1〜9 を試して解の数を数える
    for (int num = 1; num <= 9; ++num) {
        if (IsValid(board, row, col, num)) {
            board[row][col] = num;
            SolveCount(board, count, limit);
            board[row][col] = 0;

            if (count >= limit) return;
        }
    }
}

/********************************************************
 * Rng()
 * ------------------------------------------------------
 *  乱数生成器 std::mt19937 を 1 回だけ作って使い回す。
 *  シード（初期値）には「現在時刻からの経過時間」を使う。
 ********************************************************/
std::mt19937 &Rng() {
    static std::mt19937 mt(
        static_cast<unsigned int>(
            std::chrono::high_resolution_clock::now().time_since_epoch().count()
        )
    );
    return mt;
}

/********************************************************
 * FillBoard()
 * ------------------------------------------------------
 *  完成済みの 9x9 数独盤をランダムに生成する。
 *
 *  やっていることは Solve() に近いが、
 *   - 数字を 1〜9 順ではなくランダム順で試す
 *  ことで、毎回違う完成盤ができるようにしている。
 ********************************************************/
bool FillBoard(Board &board) {
    int row, col;
    if (!FindEmpty(board, row, col)) {
        // 空きマス無し → 完成
        return true;
    }

    // 1〜9 をベクターに詰める
    std::vector<int> nums(9);
    for (int i = 0; i < 9; ++i) nums[i] = i + 1;

    // 数字の順番をランダムに並び替え
    std::shuffle(nums.begin(), nums.end(), Rng());

    // ランダム順で数字を試す
    for (int num : nums) {
        if (IsValid(board, row, col, num)) {
            board[row][col] = num;
            if (FillBoard(board)) {
                // 先まで含めて完成できた → true
                return true;
            }
            // ダメだった → 戻す
            board[row][col] = 0;
        }
    }
    // どの数字もダメだった → 失敗
    return false;
}

/********************************************************
 * GeneratePuzzle()
 * ------------------------------------------------------
 *  実際にユーザーに出す「問題の盤面」を生成する。
 *
 *  手順のイメージ：
 *   1. まず完成盤（フルの答え）を1つ作る（FillBoard）
 *   2. そこからマスを消していく（0 を入れる）
 *   3. 消すたびに「解の数が1つだけか」をチェックする
 *      - 解の数を SolveCount() で数える（limit = 2）
 *      - 解が2つ以上になったら「戻して」そのマスは消さない
 ********************************************************/
Board GeneratePuzzle(int removeAttempts = 50) {
    Board board{};

    // まずは全部 0 で初期化
    for (auto &row : board) {
        row.fill(0);
    }

    // 完成盤を生成
    if (!FillBoard(board)) {
        throw std::runtime_error("Failed to generate full board");
    }

    // puzzle に完成盤をコピーし、こちらからマスを消していく
    Board puzzle = board;

    // 81マスを 0〜80 の 1次元インデックスで表現
    std::vector<int> cells(81);
    for (int i = 0; i < 81; ++i) {
        cells[i] = i;
    }

    // マスを消す順番をランダムにする
    std::shuffle(cells.begin(), cells.end(), Rng());

    int attempts = removeAttempts; // 「戻した回数」を制御するためのパラメータ

    for (int idx : cells) {
        if (attempts <= 0) {
            // もう調整したくない → ここで終了
            break;
        }

        int r = idx / 9;
        int c = idx % 9;

        if (puzzle[r][c] == 0) {
            // すでに空ならスキップ
            continue;
        }

        // 一旦このマスの数字を消してみる
        int backup = puzzle[r][c];
        puzzle[r][c] = 0;

        // 解の数が1通りだけかチェックするためのコピー
        Board tmp = puzzle;
        int count = 0;
        SolveCount(tmp, count, 2); // 2つ見つかった時点で打ち切る

        if (count != 1) {
            // 解が1つ以外（0 or 2以上）→ 良くないので元に戻す
            puzzle[r][c] = backup;
            --attempts; // 調整失敗カウントを増やすイメージ
        }
    }

    return puzzle;
}

/********************************************************
 * BoardsEqual()
 * ------------------------------------------------------
 *  2つの盤面（Board）が完全に同じかどうかを比較する。
 *  - 全マスが一致 → true
 *  - 1マスでも違う → false
 *
 *  クリア判定（current と solution の一致チェック）に使用。
 ********************************************************/
bool BoardsEqual(const Board &a, const Board &b) {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (a[r][c] != b[r][c]) {
                return false;
            }
        }
    }
    return true;
}

/*******************************************************
 * ここから GUI（raylib）パート
 *******************************************************/

/********************************************************
 * GameState 構造体
 * ------------------------------------------------------
 *  数独ゲーム全体の状態をまとめて持つ。
 *
 *  - puzzle   : 出題される問題（空マスあり）
 *  - current  : プレイヤーの現在の入力状況
 *  - solution : 正しい答え（完成盤）
 *  - fixed    : 最初から置かれている数字かどうか
 *               true  → 初期配置（変更不可）
 *               false → プレイヤーが入力するマス
 *  - invalid  : ヒント表示用。「ここ間違ってるよ」を示すフラグ。
 *               true  → 現在の入力が答えと違う
 *  - solved   : 盤面全体が解けているかどうか
 ********************************************************/
struct GameState {
    Board puzzle{};
    Board current{};
    Board solution{};
    bool fixed[9][9]{};
    bool invalid[9][9]{};   // true = ヒントで「ここ間違ってる」と教える
    bool solved = false;
};

/********************************************************
 * NewGame()
 * ------------------------------------------------------
 *  新しい問題を生成して GameState を初期化する。
 *
 *  流れ：
 *   1. GeneratePuzzle() で新しい問題を作る
 *   2. current に puzzle をコピー（最初は同じ状態）
 *   3. fixed 配列を設定（最初から数字があるマス = true）
 *   4. solution に puzzle をコピーし、Solve() で答えを計算
 *   5. solved フラグや invalid をリセット
 ********************************************************/
void NewGame(GameState &state) {
    // 1. 新しい問題を生成
    state.puzzle  = GeneratePuzzle();
    state.current = state.puzzle;

    // 2. fixed / invalid をリセット＆設定
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            // puzzle に数字が入っているマスは「固定マス」
            state.fixed[r][c]   = (state.puzzle[r][c] != 0);
            // ヒント（間違いマーク）は一旦全部 false に戻す
            state.invalid[r][c] = false;
        }
    }

    // 3. 解答盤を計算
    state.solution = state.puzzle;
    if (!Solve(state.solution)) {
        // ここに来ることはほぼ無い（GeneratePuzzle が正しく動いていれば）
        throw std::runtime_error("Solver failed");
    }

    // 4. クリアフラグをリセット
    state.solved = false;
}

/********************************************************
 * main()
 * ------------------------------------------------------
 *  raylib を使った GUI アプリのエントリーポイント。
 *
 *  やっていること：
 *   - ウィンドウを作る
 *   - GameState を初期化
 *   - メインループで
 *       入力処理 → 状態更新 → 描画
 *     を繰り返す
 ********************************************************/
int main() {
    const int screenWidth  = 700;
    const int screenHeight = 800;

    // ---------- ウィンドウ生成 ----------
    // -------- Create window --------
    InitWindow(screenWidth, screenHeight, "Sudoku (C++ + raylib)");
    // FPS のターゲットを 60fps に設定（アニメーションや入力レスポンスの基準）
    SetTargetFPS(60);

    GameState state;
    NewGame(state);  // 起動時に1問作る

    // ---------- 盤面の描画位置・サイズ設定 ----------
    // -------- Board layout (position & size) --------
    const int cellSize   = 60;                // 1マスの一辺のピクセル数
    const int gridSizePx = cellSize * 9;      // 盤全体（9マス分）の大きさ
    const int gridX      = (screenWidth  - gridSizePx) / 2; // 画面中央に配置
    const int gridY      = 100;               // 上から少し下げた位置に配置

    // 現在選択されているマスの位置（何も選ばれていないときは -1）
    int selectedRow = -1;
    int selectedCol = -1;

    /*******************************************************
     * メインループ
     * ----------------------------------------------------
     * WindowShouldClose() が true になるまで繰り返す。
     * （×ボタンを押した / Alt+F4 / ESC など）
     *******************************************************/
    while (!WindowShouldClose()) {

        /**********************
         * --- Input 処理 ---
         **********************/
        
        // ===== マウス左クリックでマス選択 =====
        // ===== Mouse left click: select a cell =====
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            // 現在のマウス座標を取得
            Vector2 mp = GetMousePosition();

            // クリック位置が盤面の矩形の中に入っているかチェック
            if (mp.x >= gridX && mp.x < gridX + gridSizePx &&
                mp.y >= gridY && mp.y < gridY + gridSizePx) {

                // マウス座標 → 何行目・何列目かを計算
                int col = static_cast<int>((mp.x - gridX) / cellSize);
                int row = static_cast<int>((mp.y - gridY) / cellSize);

                // 選択中セルを更新
                selectedRow = row;
                selectedCol = col;
            }
        }

        // ===== キーボード（数字入力） =====
        // ===== Keyboard input (numbers) =====
        // GetKeyPressed() は「今回のフレームで押されたキー 1つ」を返す。
        int key = GetKeyPressed();

        // セルが選択されていて、何かしらキーが押されていた場合
        if (selectedRow != -1 && selectedCol != -1 && key != 0) {

            // 「固定マス」はユーザーが書き換えできないようにする
            if (!state.fixed[selectedRow][selectedCol]) {

                int value = -1; // 入力すべき値（0〜9）をここにセットする

                // -------- 数字キー "1〜9"（キーボード上段）--------
                // -------- Number keys "1-9" (top row) --------
                if (key >= KEY_ONE && key <= KEY_NINE) {
                    value = key - KEY_ZERO;  // '1' → 1 になるように計算
                }

                // -------- テンキー "1〜9" --------
                // -------- Numpad "1-9" --------
                if (key >= KEY_KP_1 && key <= KEY_KP_9) {
                    value = key - KEY_KP_0;  // NumPad1 → 1 になるように計算
                }

                // -------- 0 / Delete / Backspace：マスを空にする --------
                // -------- 0 / Delete / Backspace: clear the cell --------
                if (key == KEY_ZERO || key == KEY_KP_0 ||
                    key == KEY_BACKSPACE || key == KEY_DELETE) {
                    value = 0;
                }

                // ここまでで value に 0〜9 が入っていれば、その値でマスを更新
                if (value >= 0 && value <= 9) {
                    state.current[selectedRow][selectedCol] = value;

                    // 入れ直したので、そのマスの「間違いフラグ」を一旦クリア
                    // → 再度 H を押したときに最新の状態で判定される
                    state.invalid[selectedRow][selectedCol] = false;
                }

                // 盤面全体が正解と一致しているかチェックして、solved を更新
                state.solved = BoardsEqual(state.current, state.solution);
            }
        }

        // ===== Hキー：間違っているマスをヒント表示（赤く） =====
        // ===== H key: highlight wrong cells (red hint) =====
        if (IsKeyPressed(KEY_H)) {
            for (int r = 0; r < 9; ++r) {
                for (int c = 0; c < 9; ++c) {
                    // 初期配置のマスは間違い判定の対象外（絶対正しいので）
                    if (state.fixed[r][c]) {
                        state.invalid[r][c] = false;
                        continue;
                    }

                    int cur = state.current[r][c];   // 現在の入力
                    int ans = state.solution[r][c];  // 正解

                    if (cur != 0 && cur != ans) {
                        // 入力されていて、かつ正解と違う → 間違いマス
                        state.invalid[r][c] = true;
                    } else {
                        // 空マス or 正解通り → 間違ってはいない
                        state.invalid[r][c] = false;
                    }
                }
            }
        }

        // ===== Nキー：新しい問題を作る =====
        // ===== N key: generate a new puzzle =====
        if (IsKeyPressed(KEY_N)) {
            NewGame(state);
            selectedRow = selectedCol = -1; // 選択もクリア
        }

        // ===== Sキー：解答を全部埋める =====
        // ===== S key: fill with the solution =====
        if (IsKeyPressed(KEY_S)) {
            // current を solution で上書き
            state.current = state.solution;
            state.solved  = true;

            // もう全て正解なので間違いフラグは全部消す
            for (int r = 0; r < 9; ++r) {
                for (int c = 0; c < 9; ++c) {
                    state.invalid[r][c] = false;
                }
            }
        }

        /**********************
         * --- Draw 描画処理 ---
         **********************/
        BeginDrawing();                 // 描画開始
        ClearBackground(RAYWHITE);      // 画面全体を白で塗りつぶし

        // ---------- タイトル文字 ----------
        // -------- Title text --------
        const char *title = "Sudoku";
        int titleFontSize = 40;
        int titleWidth = MeasureText(title, titleFontSize);

        DrawText(
            title,
            screenWidth / 2 - titleWidth / 2, // 中央揃え
            30,
            titleFontSize,
            DARKBLUE
        );

        // ---------- 操作説明テキスト ----------
        // -------- Controls/help text --------
        DrawText(
            "Click: select | 1-9/NumPad: input | 0/Del: clear | N: new | S: solution | H: hint (wrong cells)",
            20, 70, 18, DARKGRAY
        );

        // ---------- 盤面（セル）描画 ----------
        // -------- Draw board (cells) --------
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {

                // このマスの左上の描画座標
                int x = gridX + c * cellSize;
                int y = gridY + r * cellSize;

                // セルの背景色（デフォルトは白）
                Color cellColor = RAYWHITE;

                // 選択中のマスなら、少し薄い青でハイライト
                if (r == selectedRow && c == selectedCol) {
                    cellColor = Color{220, 240, 255, 255};
                }

                // セル背景を塗る
                DrawRectangle(x, y, cellSize, cellSize, cellColor);

                // ---- 数字の描画 ----
                int value = state.current[r][c];
                if (value != 0) {
                    // 1文字の数字を文字列として用意（"1" 〜 "9"）
                    char buf[2] = { static_cast<char>('0' + value), '\0' };
                    int fontSize = 32;

                    int textW = MeasureText(buf, fontSize);
                    int textX = x + (cellSize - textW) / 2;
                    int textY = y + (cellSize - fontSize) / 2 + 4;

                    // デフォルトの色：
                    //   初期配置（fixed=true）   → 黒
                    //   プレイヤーが入れた数字 → 青
                    Color numColor = state.fixed[r][c] ? BLACK : BLUE;

                    // ヒントで「間違っている」と判定されたマスは赤に上書き
                    if (state.invalid[r][c]) {
                        numColor = RED;
                    }

                    // 数字を描画
                    DrawText(buf, textX, textY, fontSize, numColor);
                }
            }
        }

        // ---------- グリッド線（マスの枠線）描画 ----------
        // -------- Draw grid lines (cell borders) --------
        for (int i = 0; i <= 9; ++i) {
            int x = gridX + i * cellSize;
            int y = gridY + i * cellSize;

            // 3マスごとの区切り（0,3,6,9）は太線扱いで黒、
            // それ以外（1,2,4,5,7,8）は薄いグレー。
            Color lineColor = (i % 3 == 0) ? BLACK : LIGHTGRAY;

            // 縦線
            DrawLine(x, gridY, x, gridY + gridSizePx, lineColor);
            // 横線
            DrawLine(gridX, y, gridX + gridSizePx, y, lineColor);
        }

        // ---------- クリアメッセージ ----------
        // -------- Clear message --------
        if (state.solved) {
            const char *msg = "Solved!";
            int msgFontSize = 30;
            int msgWidth = MeasureText(msg, msgFontSize);

            DrawText(
                msg,
                screenWidth / 2 - msgWidth / 2,
                gridY + gridSizePx + 20,
                msgFontSize,
                DARKGREEN
            );
        }

        EndDrawing();  // 描画終了 → 画面に反映
    }

    // ウィンドウを閉じて終了
    CloseWindow();
    return 0;
}
