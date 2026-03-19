#include <iostream>
#include <algorithm>
#include <random>

#include "env.h"
#include "config.h"


CastleEnv::CastleEnv() {
    reset();
}


void CastleEnv::reset() {

    grid_m = Config::GRID_M;
    grid_n = Config::GRID_N;

    episode = 1;
    max_episode = Config::MAX_EPISODE;

    castle_hp = Config::INITIAL_CASTLE_HP;
    gold = 0;

    max_archer = Config::MAX_ARCHER;

    archers.clear();
    enemies.clear();

    // 초기 궁수 1명
    // 위치는 일단 가운데 열에 둠
    Archer first_archer(grid_m / 2, Config::INITIAL_ATTACK, Config::INITIAL_RANGE);
    archers.push_back(first_archer);

}


void CastleEnv::render() const {
    std::cout << "\n====================================\n";
    std::cout << "Episode      : " << episode << " / " << max_episode << "\n";
    std::cout << "Castle HP    : " << castle_hp << "\n";
    std::cout << "Gold         : " << gold << "\n";
    std::cout << "Archers      : " << archers.size() << " / " << max_archer << "\n";
    std::cout << "Alive Enemies: " << count_alive_enemies() << "\n";

    std::cout << "\n[Archers]\n";
    for (int i = 0; i < static_cast<int>(archers.size()); i++) {
        std::cout << "  Archer " << i
                  << " | col=" << archers[i].get_col()
                  << " atk=" << archers[i].get_attack()
                  << " range=" << archers[i].get_range()
                  << "\n";
    }

    // std::cout << "\n[Enemies]\n";
    // for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
    //     if (!enemies[i].is_alive()) continue;

    //     std::cout << "  Enemy " << i
    //               << " | row=" << enemies[i].get_row()
    //               << " col=" << enemies[i].get_col()
    //               << " hp=" << enemies[i].get_hp()
    //               << " reward=" << enemies[i].get_reward()
    //               << "\n";
    // }

    std::cout << "====================================\n";
}

bool CastleEnv::is_terminal() const {
    return (castle_hp <= 0) || (episode > max_episode);
}

bool CastleEnv::is_victory() const {
    return (castle_hp > 0) && (episode > max_episode);
}


void CastleEnv::step() {
    if (is_terminal()) {
        return;
    }

    std::cout << "\n========== TURN " << episode << " ==========\n";

    spawn_enemies();
    attack_phase();
    upgrade_phase();
    enemy_move_phase();

    episode++;
}

void CastleEnv::spawn_enemies() {
    std::cout << "\n[Spawn Phase]\n";

    // 랜덤 엔진 (static으로 유지하는 게 좋음)
    static std::random_device rd;
    static std::mt19937 gen(rd());

    // 1 ~ grid_m 사이 개수
    std::uniform_int_distribution<> count_dist(1, grid_m);
    int spawn_count = count_dist(gen);

    // 열 후보 생성 (0 ~ grid_m-1)
    std::vector<int> cols(grid_m);
    for (int i = 0; i < grid_m; i++) {
        cols[i] = i;
    }

    // 셔플 후 앞에서 spawn_count만 사용 → 중복 없는 랜덤 선택
    std::shuffle(cols.begin(), cols.end(), gen);

    int hp = Config::INITIAL_ENEMY_HEALTH + (episode - 1);
    hp = std::min(hp, Config::MAX_ENEMY_HEALTH);

    int reward = Config::INITIAL_ENEMY_GOLD + (episode - 1) / 5;
    reward = std::min(reward, Config::MAX_ENEMY_GOLD);

    for (int i = 0; i < spawn_count; i++) {
        int col = cols[i];

        enemies.emplace_back(0, col, hp, reward);

        std::cout << "Enemy spawned at (0, " << col << ")"
                  << " hp=" << hp
                  << " reward=" << reward << "\n";
    }
}



void CastleEnv::attack_phase() {
    std::cout << "\n[Attack Phase]\n";

    std::vector<int> target_indices;

    for (int i = 0; i < static_cast<int>(archers.size()); i++) {
        int best_idx = -1;
        int best_dist = 1e9;
        int best_col = 1e9;

        for (int j = 0; j < static_cast<int>(enemies.size()); j++) {
            if (!enemies[j].is_alive()) continue;

            int archer_row = grid_n;
            int archer_col = archers[i].get_col();

            int enemy_row = enemies[j].get_row();
            int enemy_col = enemies[j].get_col();

            int dist = std::abs(archer_row - enemy_row) + std::abs(archer_col - enemy_col);

            if (dist > archers[i].get_range()) continue;

            if (dist < best_dist) {
                best_dist = dist;
                best_col = enemy_col;
                best_idx = j;
            } else if (dist == best_dist && enemy_col < best_col) {
                best_col = enemy_col;
                best_idx = j;
            }
        }

        if (best_idx != -1) {
            target_indices.push_back(best_idx);
            std::cout << "Archer " << i << " targets Enemy " << best_idx << "\n";
        } else {
            std::cout << "Archer " << i << " found no target.\n";
        }
    }

    for (int i = 0; i < static_cast<int>(target_indices.size()); i++) {
        int enemy_idx = target_indices[i];
        enemies[enemy_idx].take_damage(archers[i].get_attack());
    }

    int killed_count = 0;
    for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
        if (enemies[i].is_alive()) continue;
        if (!enemies[i].is_reward_claimed()) {
            killed_count++;
        }
    }

    reward_phase(killed_count);
}


void CastleEnv::reward_phase(int killed_count) {
    int earned_gold = 0;

    for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
        if (!enemies[i].is_alive() && !enemies[i].is_reward_claimed()) {
            earned_gold += enemies[i].get_reward();
            enemies[i].claim_reward();
        }
    }

    gold += earned_gold;

    std::cout << "\n[Reward Phase]\n";
    std::cout << "Killed enemies this turn: " << killed_count << "\n";
    std::cout << "Earned gold: " << earned_gold << "\n";
    std::cout << "Current gold: " << gold << "\n";
}

void CastleEnv::upgrade_phase() {
    std::cout << "\n[Upgrade Phase]\n";

    while (true) {
        std::cout << "\nChoose upgrade action:\n";
        std::cout << "1. Add archer (" << Config::BASE_ARCHER_COST << " gold)\n";
        std::cout << "2. Upgrade one archer attack (" << Config::BASE_UPGRADE_ATK_COST << " gold)\n";
        std::cout << "3. Upgrade one archer range (" << Config::BASE_UPGRADE_RANGE_COST << " gold)\n";
        std::cout << "4. Heal castle (" << Config::BASE_HEAL_COST << " gold)\n";
        std::cout << "5. Skip\n";
        std::cout << "Input: ";

        int choice;
        std::cin >> choice;

        if (choice == 1) {
            add_archer();
        } else if (choice == 2) {
            upgrade_archer_attack();
        } else if (choice == 3) {
            upgrade_archer_range();
        } else if (choice == 4) {
            heal_castle();
        } else if (choice == 5) {
            std::cout << "Skip upgrade phase.\n";
            break;
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
}

void CastleEnv::enemy_move_phase() {
    std::cout << "\n[Enemy Move Phase]\n";

    for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
        if (!enemies[i].is_alive()) continue;

        enemies[i].move_down();

        if (enemies[i].get_row() >= grid_n) {
            castle_hp--;
            enemies[i].kill_without_reward();

            std::cout << "An enemy reached the castle. Castle HP -1\n";
        }
    }

    std::cout << "Castle HP after enemy move: " << castle_hp << "\n";
}
