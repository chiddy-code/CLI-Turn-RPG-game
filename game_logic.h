#ifndef GAME_LOGIC
#define GAME_LOGIC
#include <random>
#include <string>

int Random(int lower_num, int higher_num);


class Stats
{

public:
    int max_hp;
    int hp;
    int exp;
    int str;
    int vit;
    int atk;
    int def;
    int level;
};

class Me : public Stats
{
public:
    int damage;
    int out;
    Me();

    void dmgWarn();

    void healthWarn();

    void levelUp(Me &a);
};

class Foe : public Stats
{
public:
    int damage;
    int out;
    void dmgWarn();   
};


class Action {

    public:
        int DamageFoe(Me &a, Foe &b);
        int DamagePlyr(Foe &a, Me &b);
        void heal(Me &a, int grade);
        void heal(Foe &a, int grade);

};


#endif