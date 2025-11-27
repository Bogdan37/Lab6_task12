#include <iostream>
#include <ctime>
#include "game.h"

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::cout << "--- Coroutine Game Started ---\n";


    GameState game;
    game.num1 = 10;
    game.num2 = 12;
    long long startSum = game.currentSum();
    game.targetSum = startSum * 10;

    std::cout << "Initial numbers: " << game.num1 << ", " << game.num2 << "\n";
    std::cout << "Initial sum: " << startSum << "\n";
    std::cout << "Target sum (>=): " << game.targetSum << "\n";
    std::cout << "------------------------------------------\n";


    Task player1 = playerCoroutine("Player 1", game);
    Task player2 = playerCoroutine("Player 2", game);


    while (!game.isGameOver) {
        player1.resume();
        if (game.isGameOver) break;

        player2.resume();
    }

    std::cout << "------------------------------------------\n";
    std::cout << "Game Over. Winner: " << game.winnerName << "\n";

    return 0;
}