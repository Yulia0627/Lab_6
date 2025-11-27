#include "coroutine.h"
#include <iostream>

Player playerCoroutine(GameState& state, int playerId, mt19937& rng, uniform_int_distribution<int>& distMove, uniform_int_distribution<int>& distVar)
{
    MoveType::T* lastMovePtr;

    if (playerId == 1)
        lastMovePtr = &state.lastMoveP1;
    else
        lastMovePtr = &state.lastMoveP2;

    MoveType::T& lastMove = *lastMovePtr;

    while (!state.gameOver) {

        MoveType::T type;
        char var;
        int* x;

        while (true)
        {
            do {
                type = static_cast<MoveType::T>(distMove(rng));
            } while (type == lastMove);

            if (distVar(rng) == 0)
            {
                var = 'a';
                x = &state.a;
            }
            else
            {
                var = 'b';
                x = &state.b;
            }

            if (type == MoveType::DIV3 && (*x % 3 != 0))
                continue;

            break;
        }

        if (type == MoveType::ADD1) (*x)++;
        else if (type == MoveType::MUL2) (*x) *= 2;
        else if (type == MoveType::DIV3) (*x) /= 3;

        lastMove = type;

        Move m{ playerId, type, var, state.a, state.b };

        if (state.a + state.b >= 10 * state.initialSum) {
            state.gameOver = true;
            co_yield m;
            co_return;
        }

        co_yield m;
    }

    co_return;
}
