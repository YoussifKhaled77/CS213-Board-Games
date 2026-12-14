#include "Diamond_Game.h"
#include <cstdlib>

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLANK) {}

bool DiamondBoard::is_playable(int row, int column) const {
    return in_bounds(row, column) &&
           ((row == 0 && column == 2) ||
            (row == 1 && (column == 1 || column == 2 || column == 3)) ||
            (row == 2 && (column == 0 || column == 1 || column == 2 || column == 3 || column == 4)) ||
            (row == 3 && (column == 1 || column == 2 || column == 3)) ||
            (row == 4 && column == 2));
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!is_playable(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

vector<DiamondBoard::Line> DiamondBoard::find_lines(char symbol, int length) const {
    static const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };
    vector<Line> lines;

    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            if (!is_playable(row, column)) continue;

            for (int direction = 0; direction < 4; direction++) {
                vector<pair<int, int>> cells;
                bool matches = true;

                for (int offset = 0; offset < length; offset++) {
                    int x = row + directions[direction][0] * offset;
                    int y = column + directions[direction][1] * offset;
                    if (!is_playable(x, y) || board[x][y] != symbol) {
                        matches = false;
                        break;
                    }
                    cells.emplace_back(x, y);
                }

                if (matches) {
                    lines.push_back({direction, cells});
                }
            }
        }
    }

    return lines;
}

bool DiamondBoard::has_winning_pair(char symbol) const {
    vector<Line> three_lines = find_lines(symbol, 3);
    vector<Line> four_lines = find_lines(symbol, 4);

    for (const Line& three_line : three_lines) {
        for (const Line& four_line : four_lines) {
            if (three_line.direction == four_line.direction) continue;

            for (const auto& three_cell : three_line.cells) {
                for (const auto& four_cell : four_line.cells) {
                    if (three_cell == four_cell) return true;
                }
            }
        }
    }

    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_pair(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 13 && !has_winning_pair('X') && !has_winning_pair('O');
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(13 - n_moves);

    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            if (is_playable(row, column) && board[row][column] == BLANK) {
                moves.emplace_back(row, column, symbol);
            }
        }
    }

    return moves;
}

vector<vector<char>> DiamondBoard::get_display_matrix() const {
    vector<vector<char>> display_matrix = board;

    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            if (!is_playable(row, column)) {
                display_matrix[row][column] = '\0';
            } else if (display_matrix[row][column] == BLANK) {
                display_matrix[row][column] = '.';
            }
        }
    }

    return display_matrix;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

void DiamondConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    cout << "\n    0   1   2   3   4\n";
    for (int row = 0; row < static_cast<int>(matrix.size()); row++) {
        cout << " " << row << " |";
        for (int column = 0; column < static_cast<int>(matrix[row].size()); column++) {
            if (matrix[row][column] == '\0') {
                cout << "    ";
            } else {
                cout << " " << matrix[row][column] << "  ";
            }
        }
        cout << "\n";
    }
    cout << endl;
}

bgf::PlayerType DiamondConsoleUI::prompt_player_type(const string& label) {
    cout << "Choose " << label << " type:\n"
         << "1. Human\n"
         << "2. Random Player\n> ";
    int choice = 1;
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    return choice == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string label = "Player " + to_string(i + 1);
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        char symbol = (i == 0) ? 'X' : 'O';
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbol);
        } else {
            players[i] = make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }

    return players;
}

optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << ") - Enter your move (row and column, 0 to 4): ";
    while (!(cin >> x >> y) ||
           !player.get_board_ptr()->in_bounds(x, y) ||
           std::abs(x - 2) + std::abs(y - 2) > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter coordinates inside the diamond: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
