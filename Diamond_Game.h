#pragma once
#include "BoardGame_Framework.h"
using namespace std;

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    struct Line {
        int direction;
        vector<pair<int, int>> cells;
    };

    bool is_playable(int row, int column) const;
    vector<Line> find_lines(char symbol, int length) const;
    bool has_winning_pair(char symbol) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    vector<vector<char>> get_display_matrix() const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
protected:
    bgf::PlayerType prompt_player_type(const string& label);

public:
    DiamondConsoleUI();

    void display_board_matrix(const vector<vector<char>>& matrix) const override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
