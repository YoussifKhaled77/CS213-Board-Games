#include "FourByFour_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
    constexpr int LINE_DIRS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    constexpr int STEPS[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };
    constexpr int WIN_SCORE = 1000;
}

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    auto origin = *move.get_origin();
    int fx = origin.first;
    int fy = origin.second;
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(x, y)) return false;
    if (board[fx][fy] != s) return false;
    if (board[x][y] != BLANK) return false;
    if (abs(x - fx) + abs(y - fy) != 1) return false;

    board[fx][fy] = BLANK;
    board[x][y] = s;
    n_moves++;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    auto origin = *move.get_origin();
    int fx = origin.first;
    int fy = origin.second;
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(x, y)) return false;
    if (board[x][y] != s || board[fx][fy] != BLANK) return false;

    board[x][y] = BLANK;
    board[fx][fy] = s;
    n_moves--;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            for (const auto& d : LINE_DIRS) {
                int r2 = r + 2 * d[0];
                int c2 = c + 2 * d[1];
                if (!in_bounds(r2, c2)) continue;
                if (board[r][c] == s &&
                    board[r + d[0]][c + d[1]] == s &&
                    board[r2][c2] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    if (n_moves >= MAX_MOVES) return true;

    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';
    return get_valid_moves(opponent).empty();
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] != symbol) continue;

            for (const auto& step : STEPS) {
                int nr = r + step[0];
                int nc = c + step[1];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK) {
                    moves.emplace_back(nr, nc, symbol, r, c);
                }
            }
        }
    }
    return moves;
}

FourByFourSmartPlayer::FourByFourSmartPlayer(string name, char symbol, int depth_limit)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI),
      depth_limit(depth_limit),
      self_probe_("self", symbol, bgf::PlayerType::AI),
      opp_probe_("opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) {}

char FourByFourSmartPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourByFourSmartPlayer::evaluate(const bgf::Board<char>& board) const {
    const auto& grid = board.get_board_matrix();
    char me = symbol;
    char opp = opponent_symbol();
    int score = 0;

    for (int r = 0; r < board.get_rows(); r++) {
        for (int c = 0; c < board.get_columns(); c++) {
            for (const auto& d : LINE_DIRS) {
                if (!board.in_bounds(r + 2 * d[0], c + 2 * d[1])) continue;

                int mine = 0, theirs = 0;
                for (int k = 0; k < 3; k++) {
                    char cell = grid[r + k * d[0]][c + k * d[1]];
                    if (cell == me) mine++;
                    else if (cell == opp) theirs++;
                }

                if (mine > 0 && theirs == 0) score += (mine == 2) ? 10 : 1;
                else if (theirs > 0 && mine == 0) score -= (theirs == 2) ? 10 : 1;
            }
        }
    }
    return score;
}

int FourByFourSmartPlayer::search(bgf::Board<char>& board, int depth, int alpha, int beta, bool maximizing) const {
    if (board.is_win(self_probe_)) return WIN_SCORE - depth;
    if (board.is_win(opp_probe_)) return depth - WIN_SCORE;
    if (board.get_n_moves() >= FourByFourBoard::MAX_MOVES) return 0;

    char mover = maximizing ? symbol : opponent_symbol();
    vector<bgf::Move<char>> moves = board.get_valid_moves(mover);
    if (moves.empty()) return 0;
    if (depth >= depth_limit) return evaluate(board);

    if (maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& m : moves) {
            board.update_board(m);
            best = max(best, search(board, depth + 1, alpha, beta, false));
            board.undo_move(m);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (const auto& m : moves) {
            board.update_board(m);
            best = min(best, search(board, depth + 1, alpha, beta, true));
            board.undo_move(m);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

optional<bgf::Move<char>> FourByFourSmartPlayer::choose_move() {
    const bgf::Board<char>* real_board = get_board_ptr();
    if (!real_board) return nullopt;

    unique_ptr<bgf::Board<char>> sim = real_board->clone();
    if (!sim) return nullopt;

    vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    vector<bgf::Move<char>> best_moves;

    for (const auto& m : candidates) {
        sim->update_board(m);
        int score = search(*sim, 1, numeric_limits<int>::min(), numeric_limits<int>::max(), false);
        sim->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(m);
        } else if (score == best_score) {
            best_moves.push_back(m);
        }
    }

    uniform_int_distribution<int> pick(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[pick(rng)];
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

bgf::PlayerType FourByFourConsoleUI::prompt_player_type(const string& label) {
    cout << "Choose " << label << " type:\n"
         << "1. Human\n"
         << "2. Random Player\n"
         << "3. Smart AI\n> ";
    int choice = 1;
    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }
    if (choice == 2) return bgf::PlayerType::RANDOM;
    if (choice == 3) return bgf::PlayerType::AI;
    return bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<FourByFourSmartPlayer>(name, symbol);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << ") - Enter move (from_row from_col to_row to_col): ";
    while (!(cin >> from_x >> from_y >> to_x >> to_y) ||
        from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ||
        to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter four numbers between 0 and 3: ";
    }
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}