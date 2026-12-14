#include "Pyramid_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace {
    constexpr int LINES[7][3][2] = {
        { {1, 1}, {1, 2}, {1, 3} },
        { {2, 0}, {2, 1}, {2, 2} },
        { {2, 1}, {2, 2}, {2, 3} },
        { {2, 2}, {2, 3}, {2, 4} },
        { {0, 2}, {1, 2}, {2, 2} },
        { {0, 2}, {1, 1}, {2, 0} },
        { {0, 2}, {1, 3}, {2, 4} }
    };
}

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, VOID) {
    board[0][2] = BLANK;
    for (int c = 1; c <= 3; c++) board[1][c] = BLANK;
    for (int c = 0; c <= 4; c++) board[2][c] = BLANK;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) return false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (const auto& line : LINES) {
        if (board[line[0][0]][line[0][1]] == s &&
            board[line[1][0]][line[1][1]] == s &&
            board[line[2][0]][line[2][1]] == s) {
            return true;
        }
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

PyramidMinimaxPlayer::PyramidMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI),
      self_probe_("self", symbol, bgf::PlayerType::AI),
      opp_probe_("opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) {}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    if (sim_board.is_win(self_probe_)) return 10 - depth;
    if (sim_board.is_win(opp_probe_)) return depth - 10;
    if (sim_board.is_draw(self_probe_)) return 0;

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& m : sim_board.get_valid_moves(symbol)) {
            sim_board.update_board(m);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(m);
        }
        return best_score;
    } else {
        int best_score = numeric_limits<int>::max();
        for (const auto& m : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(m);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(m);
        }
        return best_score;
    }
}

optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& m : candidates) {
        sim_board->update_board(m);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

bgf::PlayerType PyramidConsoleUI::prompt_player_type(const string& label) {
    cout << "Choose " << label << " type:\n"
         << "1. Human\n"
         << "2. Random Player\n"
         << "3. Minimax AI\n> ";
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

array<shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = make_shared<PyramidMinimaxPlayer>(name, symbol);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << ") - Enter row (0-2) and column (0-4): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Row must be 0-2 and column 0-4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}