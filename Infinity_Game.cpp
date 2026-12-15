#include "Infinity_Game.h"

#include <iostream>
#include <limits>

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard::update_board(const bgf::Move<char>& move){
    const int row = move.get_x();
    const int column = move.get_y();
    if (!in_bounds(row, column) || board[row][column] != BLANK) return false;

    board[row][column] = move.get_symbol();
    active_moves.push_back(move);
    n_moves++;

    if (has_three_in_a_row(move.get_symbol())) return true;

    if (active_moves.size() > MAX_ACTIVE_MOVES){
        const bgf::Move<char>& oldest_move = active_moves.front();
        board[oldest_move.get_x()][oldest_move.get_y()] = BLANK;
        active_moves.erase(active_moves.begin());
    }

    return true;
}

bool InfinityBoard::has_three_in_a_row(char symbol) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }

    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false;
}

unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return make_unique<InfinityBoard>(*this);
}

vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - active_moves.size());

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == BLANK) {
                moves.emplace_back(row, column, symbol);
            }
        }
    }

    return moves;
}

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType InfinityConsoleUI::prompt_player_type(const string& label) {
    cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";
    int choice = 1;
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    return choice == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        const string label = "Player " + to_string(i + 1);
        const string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);
        const char symbol = i == 0 ? 'X' : 'O';

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }
    return players;
}

optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int row;
    int column;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(cin >> row >> column) ||
           !player.get_board_ptr()->in_bounds(row, column)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}