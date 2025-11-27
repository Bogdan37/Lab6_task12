#pragma once
#include <string>
#include "task.h"

struct GameState {
    long long num1;
    long long num2;
    long long targetSum;
    bool isGameOver = false;
    std::string winnerName;

    long long currentSum() const {
        return num1 + num2;
    }
};


Task playerCoroutine(std::string name, GameState& state);


