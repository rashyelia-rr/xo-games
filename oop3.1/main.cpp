#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Misere_TicTacToe.h"
#include "xo13.h"
#include "Numerical_TicTacToe.h"
#include "Infinity_Game.h"
#include "sus.h"
#include"four_in_a_row.h"
#include "5x5_TicTacToe.h"
#include "Word_TicTacToe.h"
#include <iostream>
#include <memory>
#include <limits>

void play_xo13() {
    auto ui = std::make_shared<XOmemoryConsoleUI>();
    auto board = std::make_shared<XOmemoryBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Misere() {
    auto ui = std::make_shared<XOmisereConsoleUI>();
    auto board = std::make_shared<XOmisereBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_numerical(){
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = make_shared<inf_ui>();
    auto b = make_shared<inf_board>();
    auto ps = ui->setup_players();

    bgf::GameEngine<char> eng(b, ps, ui);
    eng.run();
}
void play_sus() {
	auto ui = std::make_shared<SusConsoleUI>();
	auto board = std::make_shared<SusBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_four_in_a_row() {
	auto ui = std::make_shared<fourConsoleUI>();
	auto board = std::make_shared<fourBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

void play_5x5(){

    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();


    bgf::GameEngine<char> game(board, players, ui);
    game.run();

}

void play_word(){
    auto ui = std::make_shared<wordConsoleUI>();
    auto board = std::make_shared<wordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Memory Tic-Tac-Toe\n"
            << "2. Numerical Tic-Tac-Toe\n"
            << "3. Infinity Tic-Tac-Toe\n"
			<< "4. Sus Game\n"
            << "5. Four in a Row\n"
            << "6. 5x5 Tic-Tac-Toe\n."
            << "7. Word Tic-Tac-Toe\n."
            << "0. Exit\n"
            << "Choose a game: ";


        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }


        if (choice == 0) break;


        switch (choice) {
        case 1:
            play_xo13();;
            break;

        case 2:
            play_numerical();
            break;
        
        case 3:
            play_infinity();
            break;

        case 4:
            play_sus();
            break;

        case 5:
            play_four_in_a_row();
            break;

        case 6:
            play_5x5();
            break;

        case 7:
            play_word();
            break;  


        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}