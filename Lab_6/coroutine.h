#pragma once
#include <coroutine>
#include <vector>
#include <random>

using namespace std;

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

    vector<Move> protocol;

    GameState(int a, int b) : a(a), b(b), initialSum(a + b) {}
};

struct Player {
    struct promise_type {
        Move currentMove;

        Player get_return_object() {
            return Player(coroutine_handle<promise_type>::from_promise(*this));
        }
        suspend_always initial_suspend() { return {}; }
        suspend_always final_suspend() noexcept { return {}; }

        suspend_always yield_value(Move m) {
            currentMove = m;
            return {};
        }

        void return_void() {}
        void unhandled_exception() { terminate(); }
    };

    coroutine_handle<promise_type> h;

    Player(coroutine_handle<promise_type> h) : h(h) {}
    Player(Player&& other) : h(other.h) { other.h = nullptr; }
    ~Player() { if (h) h.destroy(); }

    bool resume() {
        if (!h.done()) h.resume();
        return !h.done();
    }

    Move getMove() { return h.promise().currentMove; }
};

Player playerCoroutine(GameState& state, int playerId, mt19937& rng, uniform_int_distribution<int>& distMove, uniform_int_distribution<int>& distVar);
