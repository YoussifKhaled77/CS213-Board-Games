#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char>{
private:
    static constexpr char BLANK = '.';
    int coun_three_in_row(char sym) const;
    int get_winner_score_diff()const; 

public:
    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool game_is_over(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FiveByFiveRandomPlayer : public bgf :: Player<char> {
private:
    std::mt19937 rng;
public:
    FiveByFiveRandomPlayer(std::string name , char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveAIPlayer : public bgf :: Player<char>{
public:
    FiveByFiveAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf :: ConsoleUI <char>{
public:
    FiveByFiveConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
