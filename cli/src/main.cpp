/**
 * Sudoku CLI版 / Sudoku CLI version
 *
 * このプログラムで学べること： / What you can learn from this program:
 * - 2次元配列（9x9の数独盤）の扱い方 / - How to work with a 2D array (a 9×9 Sudoku grid)
 * - 再帰（バックトラック）による探索アルゴリズム / - A search algorithm using recursion (backtracking)
 * - ランダムな数独盤の生成 / - Generating a random Sudoku board
 * - 解が1つだけになるようにパズルを作る方法 / - How to create a puzzle that has exactly one solution
 * - C++での標準ライブラリの使い方（vector, array, random など） / - Using the C++ standard library (vector, array, random, etc.)
 */

#include <array>     // std::array（固定長配列） / std::array (fixed-size array)
#include <vector>    // std::vector（可変長配列） / std::vector (dynamic array)
#include <random>    // 乱数生成（std::mt19937 など） / Random number generation (std::mt19937, etc.)
#include <chrono>    // 時刻を使って乱数の種を作る / Use the current time to seed the RNG
#include <iostream>  // 標準入出力（std::cout, std::cin） / Standard I/O (std::cout, std::cin)
#include <algorithm> // std::shuffle など / std::shuffle, etc.
#include <limits>    // std::numeric_limits（cin.ignore 用） / std::numeric_limits (for cin.ignore)

/**
 * Board 型
 * ----------------------------------------------------------
 * - 数独の盤面を表す型。 / Type representing a Sudoku board.
 * - 9行 × 9列の2次元配列。 / A 2D array of 9 rows × 9 columns.
 * - int で各マスの数字を表す。 / Each cell value is stored as an int.
 * 0   → 空のマス（まだ数字が入っていない） / 0 means an empty cell (no number yet)
 * 1〜9 → 実際の数字 / 1–9 are actual digits
 */
using Board = std::array<std::array<int, 9>, 9>;

/**
 * is_valid()
 * ----------------------------------------------------------
 * 指定した位置 (row, col) に num を置いてよいかどうかを判定する。 / Check whether num can be placed at (row, col).
 *
 * チェックすることは3つ： / There are three checks:
 * 1. 同じ「行」に同じ数字がないか / 1) No duplicate in the same row
 * 2. 同じ「列」に同じ数字がないか / 2) No duplicate in the same column
 * 3. 同じ 3x3 ブロックの中に同じ数字がないか / 3) No duplicate in the same 3x3 block
 *
 * どれか1つでも同じ数字があれば「ダメ（false）」。 / If any duplicate is found, it's invalid (false).
 * すべて問題なければ「OK（true）」を返す。 / If everything is fine, return OK (true).
 */
bool is_valid(const Board &board, int row, int col, int num) {
    // ---------- 1. 行チェック ----------
    // row 行の 0〜8 列を順番に見て、同じ数字がないか探す。 / Scan columns 0–8 in row row to check for duplicates.
    for (int c = 0; c < 9; ++c) {
        if (board[row][c] == num) {
            // すでに同じ数字が行に存在する → ダメ / The same digit already exists in the row → invalid
            return false;
        }
    }

    // ---------- 2. 列チェック ----------
    // col 列の 0〜8 行を順番に見て、同じ数字がないか探す。 / Scan rows 0–8 in column col to check for duplicates.
    for (int r = 0; r < 9; ++r) {
        if (board[r][col] == num) {
            // すでに同じ数字が列に存在する → ダメ / The same digit already exists in the column → invalid
            return false;
        }
    }

    // ---------- 3. 3×3 ブロックチェック ----------
    // (row, col) が属している 3×3 ブロックの左上のマスの座標を求める。 / Compute the top-left coordinate of the 3×3 block containing (row, col).
    // 例： row=5, col=7 の場合 → (row/3)=1, (col/3)=2 → (1*3, 2*3) = (3, 6)
    int box_r = (row / 3) * 3;
    int box_c = (col / 3) * 3;

    // ブロック内は 3行×3列 なので、0〜2の相対位置でチェックする。 / Inside a block is 3×3, so check relative offsets 0–2.
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[box_r + r][box_c + c] == num) {
                // 同じブロック内に同じ数字がある → ダメ / The same digit exists in the block → invalid
                return false;
            }
        }
    }

    // 行・列・ブロックのどこにも同じ数字が無かった → OK / No duplicates in row/column/block → OK
    return true;
}

/**
 * find_empty()
 * ----------------------------------------------------------
 * 盤面の中から「まだ数字が入っていないマス（=0）」を探す。 / Find a cell that is still empty (=0).
 *
 * 探し方： / How to search:
 * - 行 0〜8 / Rows 0–8
 * - 列 0〜8 / Columns 0–8
 * を左上から順番に見ていく。 / Scan from the top-left in order.
 *
 * 見つかったら： / If found:
 * - 引数 row, col にその場所をセットして / Set that position into the row and col arguments.
 * - true を返す / Return true.
 *
 * 1つも見つからなかったら： / If none is found:
 * - false を返す（＝盤面がすべて埋まっている） / Return false (meaning the board is completely filled).
 */
bool find_empty(const Board &board, int &row, int &col) {
    for (row = 0; row < 9; ++row) {     // 行を 0〜8 までループ / Loop rows from 0 to 8
        for (col = 0; col < 9; ++col) { // 列を 0〜8 までループ / Loop columns from 0 to 8
            if (board[row][col] == 0) {
                // 初めて見つけた空マス（0） → ここに次の数字を入れていく / First empty cell (0) found → start filling here
                return true;
            }
        }
    }
    // どこにも 0 が無い → すべてのマスが埋まっている / No 0 remains → all cells are filled
    return false;
}

/**
 * solve()
 * ----------------------------------------------------------
 * 再帰的バックトラックで数独を解く関数。 / Solve Sudoku using recursive backtracking.
 *
 * アルゴリズムの流れ： / Algorithm overview:
 * 1. 空きマスを1つ探す（find_empty）
 * 2. 見つからなかった → すべて埋まっている → クリア → true
 *    / Not found → all cells are filled → solved → true
 * 3. 1〜9 の数字を順番に試す
 *    / Try digits 1–9 in order
 * 4. その数字を置いてもよさそう（is_valid）なら
 *    / If placing that digit seems valid (is_valid)
 * - 実際に数字を置く / Actually place the number
 * - 再帰的に solve() を呼ぶ / Call solve() recursively
 * - もしそこで true が返ってきたら、そのまま true を返す / If that returns true, propagate true as-is
 * - ダメだったら（falseが返ったら）数字を元に戻して次の数字へ / If it fails (returns false), restore the cell and try the next number
 * 5. 1〜9 すべて試してダメなら false を返して一段上に戻る
 *    / If none of the digits 1–9 works, return false and backtrack to the previous level
 */
bool solve(Board &board) {
    int row, col;

    // まず「まだ空いているマス」を探す。 / First, find an empty cell.
    // 空きマスが見つからなければ、すべて埋まっている = 完成。 / If no empty cell is found, everything is filled = complete.
    if (!find_empty(board, row, col)) {
        // 空きがない → 解けている状態 → true を返して再帰を終了 / No empty cells → solved → return true and unwind recursion
        return true;
    }

    // 見つかった空きマス (row, col) に、1〜9 の数字を順番に試しで入れていく。 / For the found empty cell (row, col), try digits 1–9 one by one.
    for (int num = 1; num <= 9; ++num) {
        // その数字がルール上置いてよいかどうかチェック / Check whether that digit is allowed by the rules
        if (is_valid(board, row, col, num)) {
            // 仮にこのマスに num を置いてみる（試し置き） / Tentatively place num in this cell (trial placement)
            board[row][col] = num;

            // その状態で残りのマスも解けるかどうか、再帰的に solve() に任せる。 / Let solve() recursively determine whether the remaining cells can be solved.
            if (solve(board)) {
                // どこかの深さで「全部解けた！」となったら、
                // そのまま true を返していく。 / Just keep returning true upward.
                return true;
            }

            // ここまで来る＝num を置いても解けなかった → もとに戻す / Reaching here means placing num didn't lead to a solution → undo it
            board[row][col] = 0;
        }
    }

    // 1〜9 のどの数字を試してもダメだった → この盤面では解けない / If none of 1–9 works → this board is unsolvable
    // 呼び出し元に「失敗」として false を返す。 / Return false to the caller to indicate failure.
    return false;
}

/**
 * solve_count()
 * ----------------------------------------------------------
 * 解の数を数えるための関数。 / Function to count the number of solutions.
 *
 * 普通の solve() は「1個解が見つかったらそこで終了」だが、 / A normal solve() stops after finding one solution, but
 * solve_count() は「何通り解があるか」を数える。 / solve_count() counts how many solutions exist.
 *
 * ただし、全部数えると時間がかかるので、 / However, counting all solutions can be slow, so
 * - limit に達したらそれ以上は調べずに打ち切る。 / Stop searching once the limit is reached.
 *
 * ここでは「解が1通りだけかどうか」を判定したいので、 / Here we want to check whether there is exactly one solution,
 * - limit = 2 で呼び出すことが多い。 / It is often called with limit = 2.
 * → count が 2 になった時点で「複数解あり」と判断できる。
 *   / Once count reaches 2, we can determine that there are multiple solutions.
 */
void solve_count(Board &board, int &count, int limit = 2) {
    // すでに上限まで見つけていたら、これ以上探索しない。 / If we've already hit the limit, stop exploring further.
    if (count >= limit) return;

    int row, col;
    if (!find_empty(board, row, col)) {
        // 空きマスがない → 1つ解を発見したということ / No empty cells → one solution found
        ++count;
        return;
    }

    // 1〜9 の数字を試しながら、解の数を数えていく / Try digits 1–9 while counting solutions
    for (int num = 1; num <= 9; ++num) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            solve_count(board, count, limit);
            board[row][col] = 0;

            // 上限に達したらこれ以上深掘りしない / Don't go deeper once the limit is reached
            if (count >= limit) return;
        }
    }
}

/**
 * print_board()
 * ----------------------------------------------------------
 * 盤面をきれいにコンソール表示するための関数。 / Pretty-print the board in the console.
 *
 * 表示のルール： / Display rules:
 * - 3列ごとに縦線（|）を入れて見やすくする / Insert a vertical bar (|) every 3 columns for readability
 * - 3行ごとに横線（------）を入れて 3x3 ブロックの区切りを見せる / Insert a horizontal line every 3 rows to show 3x3 block boundaries
 * - 0（空マス）は '.' で表示 / Display 0 (empty cells) as '.'
 * - 1〜9 はそのまま数字で表示 / Display digits 1–9 as-is
 */
void print_board(const Board &board) {
    std::cout << "-------------------------" << std::endl;

    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            // 3列ごとに区切り線を入れる（ブロック境界） / Add a separator every 3 columns (block boundary)
            if (c % 3 == 0) {
                std::cout << "| ";
            }

            if (board[r][c] == 0) {
                // まだ数字が入っていないマスは '.' で表示 / Show empty cells as '.'
                std::cout << ". ";
            } else {
                // 数字が入っているマスはその数字を表示 / If a cell has a digit, display that digit
                std::cout << board[r][c] << " ";
            }
        }

        // 行の終わりにも閉じる '|' を入れる / Add a closing '|' at the end of each line
        std::cout << "|" << std::endl;

        // 3行ごとに横線を入れて 3x3 ブロックを視覚的に区切る / Add a horizontal line every 3 rows to visually separate 3x3 blocks
        if (r % 3 == 2) {
            std::cout << "-------------------------" << std::endl;
        }
    }
}

/**
 * rng()
 * ----------------------------------------------------------
 * 乱数生成器（std::mt19937）を1つだけ作って使い回す関数。 / Create one random generator (std::mt19937) and reuse it.
 *
 * static 変数として mt を定義することで、 / By defining mt as a static variable,
 * プログラム全体で同じ乱数エンジンを共有する。 / Share the same random engine across the program.
 *
 * シード（初期値）には「現在時刻からの経過時間」を使うことで、 / By using 'elapsed time from the current time' as the seed,
 * 実行するたびに異なる乱数の流れになる。 / The random sequence will differ each run.
 */
std::mt19937 &rng() {
    // high_resolution_clock::now() で「今の時刻」を取り出し、 / Get the current time with high_resolution_clock::now(),
    // time_since_epoch().count() で「開始（epoch）からの経過時間」を整数値で取得。 / Use time_since_epoch().count() to get elapsed time since epoch as an integer.
    static std::mt19937 mt(
        static_cast<unsigned int>(
            std::chrono::high_resolution_clock::now()
                .time_since_epoch().count()
        )
    );
    // static なので、最初に呼ばれたときにだけ初期化され、 / Because it's static, it's initialized only on the first call,
    // 2回目以降は同じ mt がそのまま使われる。 / From the second call on, the same mt is reused.
    return mt;
}

/**
 * fill_board()
 * ----------------------------------------------------------
 * 完成済みの数独盤（すべてのマスが埋まった状態）を、 / Create a completed Sudoku board (all cells filled),
 * ランダムに生成する関数。 / Function that generates randomly.
 *
 * やっていることは solve() とほぼ同じだが、 / It's almost the same as solve(), but
 * - 1〜9 を決まった順番ではなく、ランダムな順に試す / Try digits 1–9 in random order instead of a fixed order
 * というところがポイント。 / that's the key point.
 * これによって毎回違う完成盤が生成される。 / This makes a different completed grid generated each time.
 */
bool fill_board(Board &board) {
    int row, col;
    if (!find_empty(board, row, col)) {
        // もう空きマスがない → 完成 / No empty cells left → solved
        return true;
    }

    // 1〜9 の数字をベクターに詰める / Put digits 1–9 into a vector
    std::vector<int> nums(9);
    for (int i = 0; i < 9; ++i) {
        nums[i] = i + 1;
    }

    // 数字の順番をランダムに並べ替える / Randomly shuffle the digit order
    std::shuffle(nums.begin(), nums.end(), rng());

    // ランダム順で数字を試す / Try digits in random order
    for (int num : nums) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            if (fill_board(board)) {
                // この先まで含めて全部埋められた → 完成 / If you can fill everything from here onward → solved
                return true;
            }
            // うまくいかなかったので元に戻す / It didn't work, so revert the change
            board[row][col] = 0;
        }
    }

    // どの数字を入れてもうまくいかなかった → 失敗 / No digit worked → failure
    return false;
}

/**
 * generate_puzzle()
 * ----------------------------------------------------------
 * 実際に「問題」として出す盤面（パズル）を作る関数。 / Create the board to present as the puzzle.
 *
 * 作り方の流れ： / Construction flow:
 * 1. まず完成済みの盤面を1つ作る（fill_board）
 *    / First, create one completed board (fill_board)
 * 2. そこからいくつかのマスを消していく（0 にする）
 *    / Then, remove some cells (set them to 0)
 * 3. 消すたびに「解が1通りだけか？」をチェックする
 *    / After each removal, check whether the puzzle still has exactly one solution
 * - 解の数を solve_count() で数える（limit = 2） / Count solutions using solve_count() (limit = 2)
 * - 解が2つ以上になったら「戻して」そのマスは消さない / If there are two or more solutions, revert and do not remove that cell
 */
Board generate_puzzle(int remove_attempts = 50) {
    Board board{};

    // すべてのマスをいったん 0 で初期化する / Initialize all cells to 0 first
    for (auto &row : board) {
        row.fill(0);
    }

    // 完成盤を作る（ここで数独の答えとなる盤面が出来上がる） / Create a completed grid (this becomes the Sudoku solution board)
    if (!fill_board(board)) {
        throw std::runtime_error("Failed to generate full board");
    }

    // puzzle にコピーして、こちら側からマスを消していく / Copy into puzzle, then remove cells on this copy
    Board puzzle = board;

    // 0〜80 の数字を用意（81マスを1次元で表したインデックス） / Prepare numbers 0–80 (a 1D index for the 81 cells)
    std::vector<int> cells(81);
    for (int i = 0; i < 81; ++i) {
        cells[i] = i;
    }

    // マスを消していく順番をランダムにシャッフル / Shuffle the order of cells to remove randomly
    std::shuffle(cells.begin(), cells.end(), rng());

    int attempts = remove_attempts; // 「戻す」ことが許される回数（調整用） / Number of allowed 'reverts' (for tuning)

    for (int idx : cells) {
        if (attempts <= 0) {
            // もう調整回数が尽きたら終了（難易度のざっくり調整） / Stop when we run out of adjustment attempts (rough difficulty tuning)
            break;
        }

        // インデックス → (行, 列) に変換 / Convert index → (row, col)
        int r = idx / 9;
        int c = idx % 9;

        // すでに空ならスキップ / Skip if it's already empty
        if (puzzle[r][c] == 0) continue;

        // 一旦バックアップしてからマスを消す / Back up first, then remove the cell
        int backup = puzzle[r][c];
        puzzle[r][c] = 0;

        // 解が複数通りにならないかチェックする / Check that the puzzle does not have multiple solutions
        Board tmp = puzzle; // チェック用のコピー / A copy for checking
        int count = 0;
        solve_count(tmp, count, 2); // 解が2つ見つかったら打ち切る / Stop once two solutions are found

        if (count != 1) {
            // 解が「1つ以外」だった場合 / When the solution count is not exactly one
            //   → 複数解 or 解なし の可能性があるので、
            // このマスを消すのはやめて元に戻す。 / Don't remove this cell; restore it.
            puzzle[r][c] = backup;
            --attempts; // この「やり直し」でattemptを1減らす / Decrement attempt by 1 on each 'retry'
        }
    }

    return puzzle;
}

/**
 * wait_enter()
 * ----------------------------------------------------------
 * ユーザーが Enter キーを押すまで待つための関数。 / Function that waits for the user to press Enter.
 *
 * - 直前の std::cin >> で残った改行文字を捨てるために / To discard the leftover newline from the previous std::cin >>
 * std::cin.ignore() を使っている。 / Uses std::cin.ignore().
 */
void wait_enter() {
    // 入力バッファに残っている文字をすべて捨てる（特に改行） / Discard all remaining characters in the input buffer (especially newlines)
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\nPress Enter to show solution..." << std::endl;

    // ユーザーが Enter を押すのを待つ / Wait for the user to press Enter
    std::cin.get();
}

/**
 * game_loop()
 * ----------------------------------------------------------
 * CLI（コンソール）でのメインループ。 / Main loop for the CLI (console).
 *
 * やっていること： / What it does:
 * - メニュー表示 / Display the menu
 * - 「新しいパズルを生成」か「終了」を選んでもらう / Let the user choose 'Generate a new puzzle' or 'Exit'
 * - パズルと解答を順番に表示する / Display the puzzle and then the solution
 */
void game_loop() {
    while (true) {
        std::cout << "\n==== Sudoku C++ ====\n";
        std::cout << "1) Generate new puzzle\n";
        std::cout << "2) Exit\n";
        std::cout << "Choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            // 数字以外が入力された場合などに備えた簡単なエラー処理 / Basic error handling (e.g., non-numeric input)
            std::cout << "Input error. Exiting.\n";
            return;
        }

        if (choice == 2) {
            // ユーザーが 2 を選んだ → 終了 / User chose 2 → exit
            std::cout << "Bye.\n";
            return;
        } else if (choice == 1) {
            // 新しいパズルを生成するモード / Mode for generating a new puzzle
            try {
                // 1. パズル生成 / 1. Generate a puzzle
                Board puzzle = generate_puzzle();

                std::cout << "\n[Puzzle]\n";
                print_board(puzzle);

                // 2. Enter キー待ち → 解答表示 / 2. Wait for Enter → show the solution
                wait_enter();

                // 3. 解答盤を求める（puzzle から解を探す） / 3. Solve the puzzle (find a solution from puzzle)
                Board solution = puzzle;
                if (solve(solution)) {
                    std::cout << "\n[Solution]\n";
                    print_board(solution);
                } else {
                    // ここに来ることはほぼ無いが、万が一 solver がバグったとき用 / This almost never happens, but it's here in case the solver is buggy
                    std::cout << "No solution found (bug?).\n";
                }

            } catch (const std::exception &ex) {
                // 生成中に例外（エラー）が飛んできたときの処理 / Handling when an exception (error) occurs during generation
                std::cout << "Error: " << ex.what() << "\n";
            }
        } else {
            // 1 と 2 以外が入力されたときのフォロー / Fallback when input is not 1 or 2
            std::cout << "Please choose 1 or 2.\n";
        }
    }
}

/**
 * main()
 * ----------------------------------------------------------
 * プログラムのエントリーポイント（入り口）。 / Program entry point.
 * try-catch をつけておくことで、 / By adding try-catch,
 * 予期せぬ例外が起きたときもメッセージを出せるようにしている。 / Also prints a message if an unexpected exception occurs.
 */
int main() {
    try {
        // 実際の処理は game_loop() に任せる / Delegate the actual work to game_loop()
        game_loop();
    } catch (const std::exception &ex) {
        // 予期しない例外が発生したときの最終的な保険 / Final safeguard for unexpected exceptions
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}