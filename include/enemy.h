#pragma once

class Enemy {
private:
    int row;
    int col;
    int hp;
    int reward;

    bool alive;
    bool reward_claimed;

public:
    Enemy(int row, int col, int hp, int reward);

    int get_row() const;
    int get_col() const;
    int get_hp() const;
    int get_reward() const;

    bool is_alive() const;
    bool is_reward_claimed() const;

    void take_damage(int damage);
    void move_down();
    void claim_reward();
    void kill_without_reward();
};