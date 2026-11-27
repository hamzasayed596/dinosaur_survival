#pragma once
#include "player.h"
#include "dino.h"

class Encounter
{
public:
    Player &p;
    Dino d;
    int zone,hid,noise,turn,calm,lured,chased,aware,called,lureduse;

    Encounter(Player &pl,Dino dd,int zn);
    int cover();
    int psp();
    int notice();
    void spot();
    void react();
    void hit();
    void show();
    void watch();
    void moveaway();
    void dohide();
    void dorun();
    bool itemmenu();
    bool throwfood(int i);
    bool toolmenu();
    void fight();
    int check();
    int run();
};
