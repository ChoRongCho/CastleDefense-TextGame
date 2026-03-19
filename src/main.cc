#include <iostream>
#include "env.h"

int main() {
    CastleEnv env;
    env.reset();

    while (!env.is_terminal()) {
        env.render();
        env.step();
    }

    env.render();

    if (env.is_victory()) {
        std::cout << "\nVictory!\n";
    } else {
        std::cout << "\nDefeat!\n";
    }

    return 0;
}