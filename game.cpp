/*

Terminal Output Text Color
--------------------------

\033[30  -> \033[0 - Black
\033[31  -> \033[0 - Red
\033[31  -> \033[0 - Green
\033[31  -> \033[0 - Yellow
\033[31  -> \033[0 - Blue
\033[31  -> \033[0 - Magenta
\033[31  -> \033[0 - Cyan
\033[31  -> \033[0 - White
\033[31  -> \033[0 - Gray
\033[31  -> \033[0 - Bright Red
\033[31  -> \033[0 - Bright Green
\033[31  -> \033[0 - Bright Yellow
\033[31  -> \033[0 - Bright Blue
\033[31  -> \033[0 - Bright Magenta
\033[31  -> \033[0 - Bright Cyan
\033[31  -> \033[0 - Bright White
---------------------------------

Terminal Output Text Styles
----------------------------

033[31  -> \033[0 - Reset
\033[31  -> \033[0 - Bold
\033[31  -> \033[0 - Dim
\033[31  -> \033[0 - Italic
\033[31  -> \033[0 - Underline
\033[31  -> \033[0 - Inverse
\033[31  -> \033[0 - TBC
\033[31  -> \033[0 - Bright Magenta
\033[31  -> \033[0 - Bright Cyan
\033[31  -> \033[0 - Bright White


*/

#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <unordered_map>
#include <random>
#include "game_logic.h"
using namespace std;

int Random(int lower_num, int higher_num)
{
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> dist(lower_num, higher_num);
    int rand = dist(gen);
    return rand;
}


Me::Me()
{
    cout << "u" << endl;
};


void Me::dmgWarn()
{
    if (out >= damage + 4)
    {
        cout << "\033[31m--- CRITICAL HIT!!! ---\033[0m" << endl;
    }
};

void Me::healthWarn()
{
    if (this->hp <= (this->max_hp) / this->vit)
    {
        cout << "\033[31m--- HEALTH CRITICAL!!! ---\033[0m" << endl;
    }
};

void Foe::dmgWarn()
{
    if (out >= damage + 4)
    {
        cout << "\033[31m--- CRITICAL HIT!!! ---\033[0m" << endl;
    }
};

int Action::DamageFoe(Me &a, Foe &b)
{
    int offense = a.atk + a.str;
    int defense = b.def + b.vit;
    a.damage = offense - defense;

    a.out = a.damage < 0 ? 0 : Random(a.damage, a.damage + 5);

    return a.out;
};

int Action::DamagePlyr(Foe &a, Me &b)
{
    int offense = a.atk + a.str;
    int defense = b.def + b.vit;
    a.damage = offense - defense;

    a.out = a.damage < 0 ? 0 : Random(a.damage, a.damage + 5);

    return a.out;
};

void Action::heal(Me &a, int grade)
{
    int restored = a.hp + (a.max_hp / ((2 * 4) / grade));
    a.hp = restored;
    cout << "\nHP restored by " << restored << " points" << endl;
    if (a.hp >= a.max_hp)
    {
        a.hp = a.max_hp;
        cout << "HP has been filled!!!" << endl;
    }
};

void Action::heal(Foe &a, int grade)
{
    int restored = a.hp + (a.max_hp / ((2 * 4) / grade));
    a.hp = restored;
    cout << "\nHP restored by " << restored << " points" << endl;
    if (a.hp >= a.max_hp)
    {
        a.hp = a.max_hp;
        cout << "HP has been filled!!!" << endl;
    }
};

void Me::levelUp(Me &a)
{
    a.level = a.level + 1;
    a.vit = a.vit + a.level + 1;
    a.def = a.def + a.vit - 2;
    a.str = a.str + a.level + 2;
    a.atk = a.atk + a.str - 1;
    a.max_hp = a.max_hp + a.vit * 2;
    a.hp = a.max_hp;
}