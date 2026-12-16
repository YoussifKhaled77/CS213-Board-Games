#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "Five_By_Five_Game.h"
#include "Word_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Numerical_Game.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

template <typename BoardType, typename UIType, typename T = char>
void run_game() {
    auto board = std::make_shared<BoardType>();
    std::shared_ptr<UIType> ui;

    if constexpr (std::is_constructible_v<UIType, std::shared_ptr<BoardType>>) {
        ui = std::make_shared<UIType>(board);
    }
    else {
        ui = std::make_shared<UIType>();
    }

    auto players = ui->setup_players();
    bgf::GameEngine<T> game(board, players, ui);
    game.run();
}

struct GameEntry {
    std::string name;
    void (*play)();
};

int main() {
    std::vector<GameEntry> games = {
        { "Classic X-O (3x3)", run_game<XOBoard, XOConsoleUI> },
        { "SUS", run_game<SUSBoard, SUSConsoleUI> },
        { "Four-in-a-row", run_game<FourBoard, FourConsoleUI> },
        { "5x5 Tic-Tac-Toe", run_game<FiveByFiveBoard, FiveByFiveConsoleUI> },
        { "Word Tic-Tac-Toe", run_game<WordGameBoard, WordGameConsoleUI> },
        { "Misere Tic-Tac-Toe", run_game<MisereBoard, MisereConsoleUI> },
        { "Diamond Tic-Tac-Toe", run_game<DiamondBoard, DiamondConsoleUI> },
        { "4x4 Tic-Tac-Toe", run_game<FourByFourBoard, FourByFourConsoleUI> },
        { "Pyramid Tic-Tac-Toe", run_game<PyramidBoard, PyramidConsoleUI> },
        { "Numerical Tic-Tac-Toe", run_game<NumericalBoard, NumericalConsoleUI, int> },
        { "Infinity Tic-Tac-Toe", run_game<InfinityBoard, InfinityConsoleUI> },
        { "Memory Tic-Tac-Toe", run_game<MemoryBoard, MemoryConsoleUI> }
    };

    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n";

        for (size_t i = 0; i < games.size(); i++) {
            std::cout << i + 1 << ". " << games[i].name << "\n";
        }
        std::cout << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        if (choice == 0) break;

        if (choice < 1 || choice > static_cast<int>(games.size())) {
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        games[choice - 1].play();
    }

    std::cout << "Goodbye!\n";
    return 0;
}