#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

using namespace std;

class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    static constexpr int MAX_MOVES = 100;

    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourSmartPlayer : public bgf::Player<char> {
private:
    int depth_limit;
    mt19937 rng{ random_device{}() };
    bgf::Player<char> self_probe_;
    bgf::Player<char> opp_probe_;

    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& board) const;
    int search(bgf::Board<char>& board, int depth, int alpha, int beta, bool maximizing) const;

public:
    FourByFourSmartPlayer(string name, char symbol, int depth_limit = 5);

    optional<bgf::Move<char>> choose_move() override;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
protected:
    bgf::PlayerType prompt_player_type(const string& label);

public:
    FourByFourConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};