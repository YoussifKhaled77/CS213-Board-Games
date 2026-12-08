#include "BoardGame_Framework.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"

#include <iostream>
#include <memory>
#include <limits>

using namespace std;

void play_numerical()
{
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();
}

void play_memory()
{
    auto board = make_shared<MemoryBoard>();
    auto ui = make_shared<MemoryConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}

int main()
{
    int choice = -1;

    while (choice != 0)
    {
        cout << "\n========== TIC-TAC-TOE GAMES ==========\n";
        cout << "1. Numerical Tic-Tac-Toe\n";
        cout << "2. Memory Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";

        if (!(cin >> choice))
        {
            if (cin.eof())
                break;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            play_numerical();
            break;

        case 2:
            play_memory();
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}