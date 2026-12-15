#include "FourInRow_Game.h"
#include <iostream>
#include <limits>

FourBoard::FourBoard() : bgf::Board<char>(6, 7, ' ') {}

int FourBoard::lowest_empty_row(int column) const {
    for (int row = rows - 1; row >= 0; row--) {
        if (board[row][column] == ' ') return row;
    }
    return -1;
}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O') return false;
    if (!in_bounds(x, y) || x != lowest_empty_row(y)) return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

int FourBoard::count_in_direction(int x, int y, int dx, int dy, char symbol) const {
    int count = 0;
    while (in_bounds(x, y) && board[x][y] == symbol) {
        count++;
        x += dx;
        y += dy;
    }
    return count;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int x = 0; x < rows; x++) {
        for (int y = 0; y < columns; y++) {
            if (count_in_direction(x, y, 0, 1, s) >= 4 ||
                count_in_direction(x, y, 1, 0, s) >= 4 ||
                count_in_direction(x, y, 1, 1, s) >= 4 ||
                count_in_direction(x, y, 1, -1, s) >= 4) {
                return true;
            }
        }
    }
    return false;
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int y = 0; y < columns; y++) {
        int x = lowest_empty_row(y);
        if (x != -1) moves.emplace_back(x, y, symbol);
    }
    return moves;
}

FourConsoleUI::FourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::shared_ptr<bgf::Player<char>> FourConsoleUI::create_player(const std::string& name, char symbol) {
    int choice;
    std::cout << "Choose " << name << " type:\n1. Human\n2. Random Computer\n> ";

    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter 1 or 2: ";
    }

    if (choice == 2) {
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }
    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player X");
    auto player1 = create_player(name1, 'X');

    std::string name2 = prompt_player_name("Player O");
    auto player2 = create_player(name2, 'O');

    return { player1, player2 };
}

std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int column;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter column (0-6): ";

    if (!(std::cin >> column) || column < 0 || column > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    const FourBoard* board = static_cast<const FourBoard*>(player.get_board_ptr());
    int row = board->lowest_empty_row(column);

    if (row == -1) return std::nullopt;
    return bgf::Move<char>(row, column, player.get_symbol());
}