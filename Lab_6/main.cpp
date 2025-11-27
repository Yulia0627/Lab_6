#include <windows.h>
#include "coroutine.h"
#include <iostream>

int main() {
    SetConsoleOutputCP(1251);

    mt19937 rng(random_device{}());
    uniform_int_distribution<int> distMove(0, 2);
    uniform_int_distribution<int> distVar(0, 1);

    GameState state(3, 4);

    Player p1 = playerCoroutine(state, 1, rng, distMove, distVar);
    Player p2 = playerCoroutine(state, 2, rng, distMove, distVar);

    while (!state.gameOver) {

        if (!p1.h.done()) {
            p1.resume();
            state.protocol.push_back(p1.getMove());
        }

        if (state.gameOver) break;

        if (!p2.h.done()) {
            p2.resume();
            state.protocol.push_back(p2.getMove());
        }
    }

    std::cout << "====== Протокол гри ======\n";
    for (auto& m : state.protocol) {

        string t;

        switch (m.type)
        {
        case MoveType::ADD1:
            t = "+1";
            break;
        case MoveType::MUL2:
            t = "*2";
            break;
        case MoveType::DIV3:
            t = "/3";
            break;
        }

        cout << "Гравець " << m.player
            << " застосував " << t
            << " до " << m.variable
            << " => (" << m.a << ", " << m.b << ")\n";
    }

    int winner = state.protocol.back().player;
    cout << "\n====== Переможець ======\n";
    cout << "Гравець " << winner << ".\n";

    return 0;
}
