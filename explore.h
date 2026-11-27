#pragma once
#include "player.h"
#include "encounter.h"

enum{rloot,rclue,rdoor,rdino,rsurv,rfinal,rtext};

struct Room
{
    int type,a,b,c,d;
    string txt;
};

struct Fac
{
    string name,intro,outro;
    int n;
    Room r[8];
};

Fac getfac(int f);
int wildmeet(Player &p,int zone);
int event(Player &p,int zone);
int searcharea(Player &p,int zone);
int rivermenu(Player &p);
int room(Player &p);
int rest(Player &p,int zone,int site);
