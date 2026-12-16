#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>
#include <unordered_set>

class WordGameBoard : public bgf::Board<char>{
private:
    static constexpr char BLANK = '.';
    std::unordered_set<std::string> dictionary;
    bool load_dictionary(const std::string&filename);
    static char normalize_char(char c);
    

public:
    explicit WordGameBoard(const std::string&dict_path = "dic.txt");
    bool update_board(const bgf::Move<char>&move) override;
    bool is_win(const bgf::Player<char>&player)const override;
    bool is_lose(const bgf::Player<char>&player)const override;
    bool is_draw(const bgf::Player<char>&player)const override;
    bool game_is_over(const bgf::Player<char>&player)const override;
    bool has_valid_word() const;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};

class WordGameRandomPlayer : public bgf :: Player<char> {
private:
    std::mt19937 rng;
public:
    WordGameRandomPlayer(std::string name , char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordGameAIPlayer : public bgf :: Player<char>{
public:
    WordGameAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordGameConsoleUI : public bgf :: ConsoleUI <char>{
public:
    WordGameConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};