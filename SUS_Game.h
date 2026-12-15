#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    int scoreS = 0;
    int scoreU = 0;

    int count_sus() const;
    void add_points(char symbol, int points);

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
    bool is_full() const;
    static char other(char symbol);
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<const SUSBoard> game_board;

    char prompt_symbol(const std::string& name);
    std::shared_ptr<bgf::Player<char>> create_player(const std::string& name, char symbol);

public:
    explicit SUSConsoleUI(std::shared_ptr<const SUSBoard> board);

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};