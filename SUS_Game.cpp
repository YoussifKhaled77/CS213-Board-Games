#include "SUS_Game.h"
#include <iostream>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

int SUSBoard::count_sus() const {
    const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    int count = 0;
    for (const auto& line : lines) {
        char first = board[line[0] / 3][line[0] % 3];
        char middle = board[line[1] / 3][line[1] % 3];
        char last = board[line[2] / 3][line[2] % 3];

        if (first == 'S' && middle == 'U' && last == 'S') {
            count++;
        }
    }
    return count;
}

void SUSBoard::add_points(char symbol, int points) {
    if (symbol == 'S') scoreS += points;
    else scoreU += points;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    char symbol = move.get_symbol();

    if (symbol != 'S' && symbol != 'U') return false;
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    int before = count_sus();
    board[x][y] = symbol;
    n_moves++;
    add_points(symbol, count_sus() - before);
    return true;
}

int SUSBoard::get_score(char symbol) const {
    return symbol == 'S' ? scoreS : scoreU;
}

bool SUSBoard::is_full() const {
    return n_moves == 9;
}

char SUSBoard::other(char symbol) {
    return symbol == 'S' ? 'U' : 'S';
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    return is_full() && get_score(s) > get_score(other(s));
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    return is_full() && get_score(s) < get_score(other(s));
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return is_full() && scoreS == scoreU;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
        }
    }
    return moves;
}

SUSConsoleUI::SUSConsoleUI(std::shared_ptr<const SUSBoard> board)
    : bgf::ConsoleUI<char>(3), game_board(board) {}

void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    std::cout << "Score  S: " << game_board->get_score('S')
              << "  U: " << game_board->get_score('U') << "\n";
}

char SUSConsoleUI::prompt_symbol(const std::string& name) {
    char symbol;
    std::cout << name << ", choose your letter (S or U): ";

    while (!(std::cin >> symbol) || (symbol != 'S' && symbol != 'U')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter capital S or U: ";
    }
    return symbol;
}

std::shared_ptr<bgf::Player<char>> SUSConsoleUI::create_player(const std::string& name, char symbol) {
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
std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1");
    char symbol1 = prompt_symbol(name1);
    auto player1 = create_player(name1, symbol1);

    std::string name2 = prompt_player_name("Player 2");
    char symbol2 = SUSBoard::other(symbol1);
    std::cout << name2 << " will use " << symbol2 << "\n";
    auto player2 = create_player(name2, symbol2);
    return { player1, player2 };
}
std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}