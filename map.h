#pragma once
#include "player.h"
#include <string>
#include <vector>
using namespace std;

class Map{
public:
    vector<string> g;
    int w,h;
    int sx[nsite],sy[nsite];
    Map();
    char at(int x,int y);
    int zone(int x,int y);
    int mark(int x,int y);
    string name(int x,int y);
    void look(Player &p);
    void show(Player &p);
};
