#pragma once
#include "player.h"

class Shop{
public:
    vector<int> st;
    void setup();
    int price(int id);
    void run(Player &p,string who);
    void buy(Player &p,int i);
    void sell(Player &p);
};
