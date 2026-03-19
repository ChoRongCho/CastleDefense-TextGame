// config.h
#pragma once

namespace Config {
// Cell
const int GRID_M = 5; // col
const int GRID_N = 10;  // row

// Game
const int MAX_ARCHER = 3;
const int INITIAL_CASTLE_HP = 5;
const int MAX_EPISODE = 50;

// Initial Cost
const int BASE_ARCHER_COST = 3;
const int BASE_UPGRADE_ATK_COST = 2;
const int BASE_UPGRADE_RANGE_COST = 2;
const int BASE_HEAL_COST = 5;

// Archer
const int INITIAL_ATTACK = 1;
const int INITIAL_RANGE = 2;
const int MAX_ATTACK = 15;
const int MAX_RANGE = GRID_N * 8 / 10;

// Enemy
const int INITIAL_ENEMY_HEALTH = 2;
const int MAX_ENEMY_HEALTH = 45;
const int INITIAL_ENEMY_GOLD = 1;
const int MAX_ENEMY_GOLD = 12;
}