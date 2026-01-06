#include "game_logic.h"
#include <iostream>
using namespace std;

Me pro;
Foe unt;
Action i;
void ActionPlayr(Me &a, Foe &b, int c);
void ActionFoe(Foe &a, Me &b, int c);
bool fallCheck(Me &a);
bool fallCheck(Foe &a, Me &b);
bool fight();
void Catch(int numInputVariable, string msg);
void checkStats(Me &a);
void ExpGain(Me &a);
void hpCheck(Me &a);
void hpCheck(Foe &a);
void Battle_foe();
void Battle_Plyr();

int main()
{

    unt.max_hp = 15;
    unt.hp = unt.max_hp;
    unt.atk = 2;
    unt.def = 1;
    unt.str = 5;
    unt.vit = 3;

    pro.max_hp = 40;
    pro.hp = pro.max_hp;
    pro.level = 0;
    pro.atk = 3;
    pro.def = 2;
    pro.str = 4;
    pro.vit = 2;

    while (true)
    {
        cout << "\nBattle start!!\n"
             << endl;
        bool b = fight();
        if (b == false)
        {
            break;
        }
        unt.hp = unt.max_hp;

        cout << "Wandering..." << endl;
        _sleep(2000);

        cout << "Monster Encountered!!";
    }

    system("PAUSE");
}

void Battle_Plyr()
{
    hpCheck(pro);
    int choice;
    int u;
    cout << "What should player do..." << endl;
    cout << "1. Attack" << endl;
    cout << "2. Heal" << endl;
    cout << "3. Stats" << endl;
    cout << "4. Pass Turn" << endl;
    cout << "" << endl;
    cout << "Input Choice -> ";
    cin >> choice;
    Catch(choice, "");
    cout << "" << endl;
    switch (choice)
    {
    case 1:
        u = i.DamageFoe(pro, unt);
        ActionPlayr(pro, unt, u);
        pro.healthWarn();
        break;
    case 2:
        i.heal(pro, 1);
        break;
    case 3:
        checkStats(pro);
        break;
    case 4:
        cout << "Turn Passed" << endl;
        break;
    default:
        cout << "Invalid Choice!!\nTurn Passed!!" << endl;
        break;
    }
}

void Battle_foe()
{
    hpCheck(unt);
    cout << "The Enemy...";
    _sleep(1300);
    int choice;
    int u;
    choice = Random(1, 2);
    switch (choice)
    {
    case 1:
        u = i.DamagePlyr(unt, pro);
        cout << "Attacks" << endl;
        ActionFoe(unt, pro, u);
        _sleep(1300);
        break;
    case 2:
        cout << "Heals" << endl;
        i.heal(unt, 1);
        break;
    default:
        cout << "Invalid Choice!!" << endl;
        break;
    }
    cout << "" << endl;
}

void ActionPlayr(Me &a, Foe &b, int c)
{
    b.hp = b.hp - c;
    a.dmgWarn();
    cout << c << " damage has been dealt!!" << endl;
}

void ActionFoe(Foe &a, Me &b, int c)
{
    b.hp = b.hp - c;
    a.dmgWarn();
    cout << "\n"
         << c << " damage has been dealt!!" << endl;
}

bool fallCheck(Me &a)
{
    if (a.hp <= 0)
    {
        cout << "You are defeated\nyou loose!!" << endl;
        return false;
    }
    else
    {
        return true;
    }
}

bool fallCheck(Foe &a, Me &b)
{

    if (a.hp <= 0)
    {
        cout << "The Enemy is dead\nyou win!!" << endl;
        ExpGain(b);
        return false;
    }
    else
    {
        return true;
    }
}

void hpCheck(Me &a)
{
    cout << "\n Player HP: " << a.hp << " / " << a.max_hp << "\n"
         << endl;
}

void hpCheck(Foe &a)
{
    cout << "\n Enemy HP: " << a.hp << " / " << a.max_hp << "\n"
         << endl;
}

bool fight()
{
    bool n;
    string v;
    while (true)
    {
        Battle_Plyr();
        bool i = fallCheck(unt, pro);

        if (i == false)
        {
            cout << "Continue journey? (y/n) -> ";
            cin >> v;
            if (v == "y") {
                n = true;
                break;
            } else {
                n = false;
                break;
            }
        }

        _sleep(2000);

        Battle_foe();
        bool u = fallCheck(pro);

           if (u == false)
        {
            string y;
            cout << "Try again!! (y/n) -> "; cin >> y;
            if (y == "y") {
                n = true;
            } else {
                n = false;
                break;
            }
        }
    }
    return n;
}

void ExpGain(Me &a)
{
    a.exp = a.exp + 16;
    cout << "16 exp gained!!" << endl;
    if (a.exp >= 32)
    {
        cout << "\nLEVEL UP!!\n"
             << endl;
        a.levelUp(a);
        _sleep(1900);
        checkStats(a);
        _sleep(5000);
        a.exp = 0;
    }
}

void checkStats(Me &a)
{
    cout << "\nThe Stats of player..." << endl;
    cout << "HP: " << a.hp << " / " << a.max_hp << endl;
    cout << "Level: " << a.level << endl;
    cout << "Exp: " << a.exp << endl;
    cout << "Atk: " << a.atk << endl;
    cout << "Def: " << a.def << endl;
    cout << "Str: " << a.str << endl;
    cout << "Vit: " << a.vit << endl;
    _sleep(5000);
    cout << "" << endl;
}

void Catch(int numInputVariable, string msg)
{
    if (cin.fail() || typeid(numInputVariable) != typeid(int))
    {
        cin.clear();
        cout << msg;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}