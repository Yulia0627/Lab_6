#pragma once
#include <vector>

struct MoveType { enum T { NONE = -1, ADD1, MUL2, DIV3 }; };

struct Move {
    int player;
    MoveType::T type;
    char variable;
    int a, b;
};

struct GameState {
    int a, b;
    int initialSum;
    bool gameOver = false;

    MoveType::T lastMoveP1 = MoveType::NONE;
    MoveType::T lastMoveP2 = MoveType::NONE;

    std::vector<Move> protocol;

    GameState(int a, int b) : a(a), b(b), initialSum(a + b) {}
};
