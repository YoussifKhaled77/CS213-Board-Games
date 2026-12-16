#include "Word_Game.h"
#include <iostream>
#include <limits>
#include <random>
#include <fstream>
#include <cctype>

WordGameBoard::WordGameBoard(const std::string& dict_path): bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_path);
}

char WordGameBoard::normalize_char(char c){
    unsigned char uc = static_cast<unsigned char>(c);
    if(std::isalpha(uc)){
        return (static_cast<char>(std::toupper(uc)));
    }
    else{
        return '\0';
    }
}

bool WordGameBoard::load_dictionary(const std::string& filename){
    std::ifstream file(filename);
    if(!file.is_open()){
        std::cerr<<"Failed to open dictionary : "<<filename<<'\n';
        return false;
        }
    std::string word;
     while(file >> word){
        if (!word.empty() && word.back() == '\r'){
            word.pop_back();
        }
        if(word.size() != 3){
        continue;
    }
        std::string normalized;
        bool valid = true;
        for(char ch : word){
            char norm = normalize_char(ch);
            if(norm == '\0'){
                valid = false;
                break;
            }
            normalized.push_back(norm);
            
        }
        if (valid){
                dictionary.insert(normalized);
            }
   
    }
    if (dictionary.empty()) {
    std::cerr << "Warning: dictionary has no valid 3-letter words.\n";
}
return true;
}

bool WordGameBoard:: has_valid_word () const{
    static constexpr int lines[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},

        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}
    };

    for (const auto& line : lines) {
        char c1 = get_cell(line[0][0], line[0][1]);
        char c2 = get_cell(line[1][0], line[1][1]);
        char c3 = get_cell(line[2][0], line[2][1]);

        if (c1 == BLANK || c2 == BLANK || c3 == BLANK) {
            continue;
        }

        std::string word = {c1, c2, c3};
        if (dictionary.find(word) != dictionary.end()) {
            return true;
        }
    }

    return false;

}

bool WordGameBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    char norm = normalize_char(move.get_symbol());
    if (norm == '\0') {
        return false;
    }

    board[x][y] = norm;
    ++n_moves;
    return true;
}

bool WordGameBoard::is_win(const bgf::Player<char>& player) const{
    (void)player;
    return has_valid_word();
}

bool WordGameBoard::is_draw(const bgf::Player<char>& player) const {
    return !is_win(player) && (n_moves >= rows * columns);
}

bool WordGameBoard::is_lose(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool WordGameBoard::game_is_over(const bgf::Player<char>& player) const {
    return is_win(player) || is_draw(player);
}

std::vector<bgf::Move<char>>WordGameBoard::get_valid_moves(char symbol)const{
    std::vector<bgf::Move<char>>moves;
    char norm_symbol = normalize_char(symbol);
    for(int r = 0; r < rows; ++r){
        for(int c = 0; c < columns; ++c){
            if(get_cell(r , c) != BLANK){
                continue;
            }
            if(norm_symbol != '\0'){
                moves.emplace_back(r , c , norm_symbol);
            }
            else{
                for(char ch = 'A'; ch <= 'Z'; ++ch){
                    moves.emplace_back(r , c , ch);
                }
            }
        }
    }
    return moves;
}

WordGameRandomPlayer::WordGameRandomPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::RANDOM),
      rng(std::random_device{}()) {}

std::optional<bgf::Move<char>> WordGameRandomPlayer::choose_move() {
    const auto* board = dynamic_cast<const WordGameBoard*>(this->get_board_ptr());
    if (!board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty() && !std::isalpha(static_cast<unsigned char>(this->symbol))) {
        moves = board->get_valid_moves('\0');
    }
    if (moves.empty()) {
        return std::nullopt;
    }

    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

WordGameAIPlayer::WordGameAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}
std::optional<bgf::Move<char>> WordGameAIPlayer::choose_move(){
    const auto* board = dynamic_cast<const WordGameBoard*>(this ->get_board_ptr());
    if (!board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> candidates = board->get_valid_moves('\0');
    if (candidates.empty()) {
        return std::nullopt;
    }

    for (const auto& mv : candidates) {
        WordGameBoard copy = *board;
        if (copy.update_board(mv) && copy.has_valid_word()) {
            return mv;
        }
    }

    static thread_local std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<std::size_t> dist(0, candidates.size() - 1);
    return candidates[dist(rng)];
}

WordGameConsoleUI::WordGameConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordGameConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char* labels[2] = { "Player 1", "Player 2" };

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<WordGameRandomPlayer>(std::move(name), '\0');
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<WordGameAIPlayer>(std::move(name), '\0');
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(std::move(name), '\0', bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> WordGameConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1;
    int c = -1;
    char ch = '\0';

    std::cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
    if (!(std::cin >> r >> c >> ch)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    unsigned char uc = static_cast<unsigned char>(ch);
    if (!std::isalpha(uc)) {
        return std::nullopt;
    }

    char norm = static_cast<char>(std::toupper(uc));
    return bgf::Move<char>(r, c, norm);
}