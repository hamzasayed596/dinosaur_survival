#pragma once
#include "player.h"
#include "map.h"
#include "explore.h"
#include "site.h"
#include "save.h"

class Game
{
public:
    Player p;
    Map m;

    void start();
    void newgame();
    void play();
    void status();
    string where();
    string banner();
    string desc();
    void explore();
    int visit(int sid);
    void move();
    int step(int dx,int dy);
    void leave();
    void rest();
    void checkmenu();
    void save();
    bool load();
    void over();
};
