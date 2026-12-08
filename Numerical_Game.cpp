#include "Numerical_Game.h"
#include <iostream>
#include <limits>
#include <random>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 1 || sym > 9) {
        return false;
    }
    if (used_numbers[sym]) {
        return false;
    }
    if (n_moves % 2 == 0 && sym % 2 == 0) {
        return false;
    }
    if (n_moves % 2 == 1 && sym % 2 != 0) {
        return false;
    }

    used_numbers[sym] = true;
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool NumericalBoard::line_sums_to_15(int a, int b, int c) const {
    return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) {
        if (line_sums_to_15(board[i][0], board[i][1], board[i][2])) {
            return true;
        }
        if (line_sums_to_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    if (line_sums_to_15(board[0][0], board[1][1], board[2][2]) ||
        line_sums_to_15(board[0][2], board[1][1], board[2][0])) {
        return true;
    }

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    if (symbol < 1 || symbol > 9 || used_numbers[symbol]) {
        return moves;
    }
    if ((n_moves % 2 == 0 && symbol % 2 == 0) || (n_moves % 2 == 1 && symbol % 2 != 0)) {
        return moves;
    }

    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

NumericalRandomPlayer::NumericalRandomPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::RANDOM),
      rng(std::random_device{}()) {}

std::optional<bgf::Move<int>> NumericalRandomPlayer::choose_move() {
    const bgf::Board<int>* board = get_board_ptr();
    if (board == nullptr) {
        return std::nullopt;
    }

    std::vector<bgf::Move<int>> all_valid_moves;

    int start_num = 1;
    if (get_symbol() % 2 != 0) {
        start_num = 1;
    } else {
        start_num = 2;
    }

    for (int num = start_num; num <= 9; num += 2) {
        std::vector<bgf::Move<int>> moves_for_num = board->get_valid_moves(num);
        for (size_t i = 0; i < moves_for_num.size(); ++i) {
            all_valid_moves.push_back(moves_for_num[i]);
        }
    }

    if (all_valid_moves.empty()) {
        return std::nullopt;
    }

    std::uniform_int_distribution<size_t> dist(0, all_valid_moves.size() - 1);
    return all_valid_moves[dist(rng)];
}

NumericalAIPlayer::NumericalAIPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<int>> NumericalAIPlayer::choose_move() {
    const bgf::Board<int>* board = get_board_ptr();
    if (board == nullptr) {
        return std::nullopt;
    }

    int start_num = 1;
    if (get_symbol() % 2 != 0) {
        start_num = 1;
    } else {
        start_num = 2;
    }

    std::vector<bgf::Move<int>> all_valid_moves;
    for (int num = start_num; num <= 9; num += 2) {
        std::vector<bgf::Move<int>> moves_for_num = board->get_valid_moves(num);
        for (size_t i = 0; i < moves_for_num.size(); ++i) {
            all_valid_moves.push_back(moves_for_num[i]);
        }
    }

    if (all_valid_moves.empty()) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<int>> temp_board = board->clone();
    if (temp_board != nullptr) {
        for (size_t i = 0; i < all_valid_moves.size(); ++i) {
            if (temp_board->update_board(all_valid_moves[i])) {
                if (temp_board->is_win(*this)) {
                    return all_valid_moves[i];
                }
                temp_board->undo_move(all_valid_moves[i]);
            }
        }
    }

    return all_valid_moves[0];
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (Odd)");

    std::string name2 = prompt_player_name("Player 2 (Even)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (Even)");

    std::shared_ptr<bgf::Player<int>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<NumericalRandomPlayer>(name1, 1);
    } else if (type1 == bgf::PlayerType::AI) {
        p1 = std::make_shared<NumericalAIPlayer>(name1, 1);
    } else {
        p1 = std::make_shared<bgf::Player<int>>(name1, 1, type1);
    }

    std::shared_ptr<bgf::Player<int>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<NumericalRandomPlayer>(name2, 2);
    } else if (type2 == bgf::PlayerType::AI) {
        p2 = std::make_shared<NumericalAIPlayer>(name2, 2);
    } else {
        p2 = std::make_shared<bgf::Player<int>>(name2, 2, type2);
    }

    return {p1, p2};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x = 0;
    int y = 0;
    int symbol = 0;

    if (player.get_symbol() % 2 != 0) {
        std::cout << player.get_name() << " (Odd) - enter row, col, and number: ";
    } else {
        std::cout << player.get_name() << " (Even) - enter row, col, and number: ";
    }

    if (!(std::cin >> x >> y >> symbol)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<int>(x, y, symbol);
}