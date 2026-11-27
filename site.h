#pragma once
#include "player.h"
#include "map.h"

enum{gstay,gback,gdie,gfin,ginv,gmap,gsave};

int meet(Player &p,int k);
int arrive(Player &p,int sid);
int sitemenu(Player &p,Map &m,int sid);
void ending(Player &p,int kind);
int sitezone(int sid);
