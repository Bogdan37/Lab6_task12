#include "game.h"
#include <iostream>
#include <vector>
#include <random>
#include <ctime>

Task playerCoroutine(std::string name, GameState& state) {

    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr) + std::hash<std::string>{}(name)));


    int lastAction = -1;

    while (!state.isGameOver) {

        if (state.currentSum() >= state.targetSum) break;

        std::vector<int> validMoves;


        if (lastAction != 1) validMoves.push_back(1);


        if (lastAction != 2) validMoves.push_back(2);


        bool canDivNum1 = (state.num1 % 3 == 0);
        bool canDivNum2 = (state.num2 % 3 == 0);

        if (lastAction != 3 && (canDivNum1 || canDivNum2)) {
            validMoves.push_back(3);
        }

        if (validMoves.empty()) {
            std::cout << name << " has no valid moves and skips turn.\n";
            co_yield 0;
            continue;
        }


        int actionIndex = rng() % validMoves.size();
        int action = validMoves[actionIndex];

        if (action == 1) {

            if (rng() % 2 == 0) state.num1++; else state.num2++;
            std::cout << name << ": Adds 1 -> ";
        }
        else if (action == 2) {

            if (rng() % 2 == 0) state.num1 *= 2; else state.num2 *= 2;
            std::cout << name << ": Multiplies by 2 -> ";
        }
        else if (action == 3) {

            if (state.num1 % 3 == 0 && state.num2 % 3 == 0) {
                if (rng() % 2 == 0) state.num1 /= 3; else state.num2 /= 3;
            } else if (state.num1 % 3 == 0) {
                state.num1 /= 3;
            } else {
                state.num2 /= 3;
            }
            std::cout << name << ": Divides by 3 -> ";
        }

        lastAction = action;
        std::cout << "[" << state.num1 << ", " << state.num2
                  << "] (Sum: " << state.currentSum() << ")\n";


        if (state.currentSum() >= state.targetSum) {
            state.isGameOver = true;
            state.winnerName = name;
            std::cout << "\n>>> " << name << " WINS! Target sum reached.\n";
        }


        co_yield 0;
    }
}
