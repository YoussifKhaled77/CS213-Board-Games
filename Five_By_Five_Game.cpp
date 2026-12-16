#include "Five_By_Five_Game.h"
#include <iostream>
#include <limits>
#include <random>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym != 'X' && sym != 'O') {
        return false;
    }
    if (n_moves % 2 == 0 && sym != 'X') {
        return false;
    }
    if (n_moves % 2 == 1 && sym != 'O') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::coun_three_in_row(char sym) const {
    int count = 0;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                ++count;
            }
        }
    }

    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                ++count;
            }
        }
    }

    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                ++count;
            }
        }
    }

    for (int r = 0; r <= 2; ++r) {
        for (int c = 2; c < 5; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym) {
                ++count;
            }
        }
    }

    return count;
}

int FiveByFiveBoard::get_winner_score_diff() const {
    return coun_three_in_row('X') - coun_three_in_row('O');
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 25) return false;
    int diff = get_winner_score_diff();
    if (player.get_symbol() == 'X') return diff > 0;
    if (player.get_symbol() == 'O') return diff < 0;
    return false;
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 25) return false;
    int diff = get_winner_score_diff();
    if (player.get_symbol() == 'X') return diff < 0;
    if (player.get_symbol() == 'O') return diff > 0;
    return false;
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves >= 25 && get_winner_score_diff() == 0;
}

bool FiveByFiveBoard::game_is_over(const bgf::Player<char>& player) const {
    return n_moves >= 25 || is_win(player) || is_lose(player) || is_draw(player);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') return moves;
    if ((n_moves % 2 == 0 && symbol != 'X') || (n_moves % 2 == 1 && symbol != 'O')) {
        return moves;
    }

    moves.reserve(25 - n_moves);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

FiveByFiveRandomPlayer::FiveByFiveRandomPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::RANDOM),
      rng(std::random_device{}()) {}

std::optional<bgf::Move<char>> FiveByFiveRandomPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(get_symbol());
    if (moves.empty()) return std::nullopt;

    std::uniform_int_distribution<size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(get_symbol());
    if (moves.empty()) return std::nullopt;

    const auto* fbf_board = dynamic_cast<const FiveByFiveBoard*>(board);
    if (!fbf_board) {
        return moves[0];
    }

    char me = get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';

    const auto& grid = fbf_board->get_board_matrix();
    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves[0];

    for (const auto& m : moves) {
        int score = 0;
        int r = m.get_x();
        int c = m.get_y();
        if (r >= 1 && r <= 3 && c >= 1 && c <= 3) score += 2;
        if (r == 2 && c == 2) score += 2;

        std::vector<std::vector<char>> copy_grid = grid;
        copy_grid[r][c] = me;

        auto eval_grid = [&](char sym) {
            int cnt = 0;
            for (int i = 0; i < 5; ++i)
                for (int j = 0; j <= 2; ++j)
                    if (copy_grid[i][j] == sym && copy_grid[i][j + 1] == sym && copy_grid[i][j + 2] == sym) ++cnt;
            for (int i = 0; i <= 2; ++i)
                for (int j = 0; j < 5; ++j)
                    if (copy_grid[i][j] == sym && copy_grid[i + 1][j] == sym && copy_grid[i + 2][j] == sym) ++cnt;
            for (int i = 0; i <= 2; ++i)
                for (int j = 0; j <= 2; ++j)
                    if (copy_grid[i][j] == sym && copy_grid[i + 1][j + 1] == sym && copy_grid[i + 2][j + 2] == sym) ++cnt;
            for (int i = 0; i <= 2; ++i)
                for (int j = 2; j < 5; ++j)
                    if (copy_grid[i][j] == sym && copy_grid[i + 1][j - 1] == sym && copy_grid[i + 2][j - 2] == sym) ++cnt;
            return cnt;
        };

        score += eval_grid(me) * 10 - eval_grid(opp) * 5;

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(1) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");

    std::string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");

    std::shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<FiveByFiveRandomPlayer>(name1, 'X');
    } else if (type1 == bgf::PlayerType::AI) {
        p1 = std::make_shared<FiveByFiveAIPlayer>(name1, 'X');
    } else {
        p1 = std::make_shared<bgf::Player<char>>(name1, 'X', type1);
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<FiveByFiveRandomPlayer>(name2, 'O');
    } else if (type2 == bgf::PlayerType::AI) {
        p2 = std::make_shared<FiveByFiveAIPlayer>(name2, 'O');
    } else {
        p2 = std::make_shared<bgf::Player<char>>(name2, 'O', type2);
    }

    return {p1, p2};
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = 0;
    int c = 0;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") - enter row and col (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}