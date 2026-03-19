#pragma once

#include <vector>
#include "archer.h"
#include "enemy.h"

class CastleEnv {
private:
    int grid_m;
    int grid_n;

    int episode;
    int max_episode;

    int castle_hp;
    int gold;

    int max_archer;

    std::vector<Archer> archers;
    std::vector<Enemy> enemies;

public:
    CastleEnv();

    void reset();
    void render() const;
    bool is_terminal() const;
    bool is_victory() const;

    void step();

private:
    void spawn_enemies();
    void attack_phase();
    void reward_phase(int killed_count);
    void upgrade_phase();
    void enemy_move_phase();

    void add_archer();
    void upgrade_archer_attack();
    void upgrade_archer_range();
    void heal_castle();

    int count_alive_enemies() const;
};