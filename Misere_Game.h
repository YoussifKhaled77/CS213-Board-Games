#pragma once
#include "BoardGame_Framework.h"
using namespace std;

class MisereTicTacToeBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool has_three_in_a_row(char symbol) const;

public:
    MisereTicTacToeBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MisereTicTacToeConsoleUI : public bgf::ConsoleUI<char> {
protected:
    bgf::PlayerType prompt_player_type(const string& label);

public:
    MisereTicTacToeConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
