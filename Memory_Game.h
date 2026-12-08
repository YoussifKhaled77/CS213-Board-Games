#pragma once
#include "BoardGame_Framework.h"
using namespace std;

class MemoryBoard : public bgf::Board<char>{
private:
    static constexpr char BLANK = ' ';

public:
    static constexpr char DISPLAY_SYMBOL = 'H';

    MemoryBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    vector<vector<char>> get_display_matrix() const override;
};

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
protected:
    bgf::PlayerType prompt_player_type(const string& label);

public:
    MemoryConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};