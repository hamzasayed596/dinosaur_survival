#pragma once
#include "player.h"

string slotfile(int s);
bool savefile(Player &p,int s,string loc);
bool loadfile(Player &p,int s,string &loc);
int slotstate(int s);
string slotinfo(int s);
