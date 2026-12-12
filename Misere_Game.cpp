#include "Misere_Game.h"

MisereTicTacToeBoard::MisereTicTacToeBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereTicTacToeBoard::has_three_in_a_row(char symbol) const {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }

    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool MisereTicTacToeBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

bool MisereTicTacToeBoard::is_lose(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool MisereTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_three_in_a_row('X') && !has_three_in_a_row('O');
}

vector<bgf::Move<char>> MisereTicTacToeBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

MisereTicTacToeConsoleUI::MisereTicTacToeConsoleUI() : bgf::ConsoleUI<char>(3) {}

bgf::PlayerType MisereTicTacToeConsoleUI::prompt_player_type(const string& label) {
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

array<shared_ptr<bgf::Player<char>>, 2> MisereTicTacToeConsoleUI::setup_players() {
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

optional<bgf::Move<char>> MisereTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << ") - Enter your move (row and column): ";
    while (!(cin >> x >> y) || !player.get_board_ptr()->in_bounds(x, y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter valid row and column: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
