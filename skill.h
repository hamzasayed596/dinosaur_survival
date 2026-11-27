#pragma once
#include <string>
#include <vector>
using namespace std;

enum{sfirst,strack,squiet,scraft,srest,nskill};

class Skill{
public:
    string name,desc;
    int lvl;
};

vector<Skill> getskills();
