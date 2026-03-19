#pragma once


#pragma once

class Archer {
private:
    int col;
    int attack;
    int range;

public:
    Archer(int col, int attack, int range);

    int get_col() const;
    int get_attack() const;
    int get_range() const;

    void upgrade_attack();
    void upgrade_range();
};