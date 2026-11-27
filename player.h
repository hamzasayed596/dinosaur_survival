#pragma once
#include "item.h"
#include "skill.h"
#include "quest.h"
#include "dino.h"
#include <string>
#include <vector>
using namespace std;

const int maxlvl=10;

enum{fpower,fgate,fcamp,fsignal,fcode,fcrash,fwatr,fgen,fboat,fbag,fworker,fkeyd,frex,fend,fparts,fdsc,nfl=fdsc+nsite};
enum{ctrack,chide,cescape,cfood,cforest,criver,chelp,ccraft,csrch,ncnt=csrch+nsite};
enum{rspear,rbow,rbandage,rkit,rfire,rshelter,rcooked,rradio,nrec};

class Player
{
public:
    string name,cause,note;
    int hp,maxhp,sta,maxsta,hunger,thirst,lvl,xp,credits;
    int bleed,leg,sick;
    int x,y,dg,steps;
    int day,tm,hacc,wx;
    int prog[nfac],fdone[nfac];
    int svs[nsv],svt[nsv];
    int fl[nfl],cnt[ncnt];
    bool clue[nclue],ach[nach],seen[ndino];
    Item wep,pck,vst;
    Inventory inv;
    vector<Quest> qs;

    Player();
    void make(string n);
    int weight();
    int cap();
    int stamax();
    int need();
    int clk();
    int armor();
    void adv(int m);
    void hourly();
    void rested(int m,int bonus);
    string timestr();
    string wxstr();
    string mood();
    bool dead();
    bool has(int id);
    int have(int id);
    bool pay(int id,int q);
    bool take(Item it,int mode);
    bool give(int id,int q,int mode);
    void addxp(int v);
    void up();
    void heal(int v);
    void hurt(int d,string why);
    void treat(int i);
    void eat(int i);
    void eatmenu();
    bool equip(int i);
    bool unequip(int s);
    int use(int i);
    void bag();
    bool dorec(int r);
    void craft();
    void show(string loc);
    void scene(string ttl,string loc,string txt);
    void skills();
    void quests();
    void achs();
    void crew();
    void talk(int k);
    void journal();
    void radiohint();
    bool skill(int k);
    bool inparty(int k);
    int party();
    void helped();
    void newclue(int k);
    void bump(int i,int n);
    void onvisit(int s);
    void onget(int id,int q);
    void oncraft(int id);
    void onfind(int k);
    void ondo(int a);
    void finish(int i);
    void unlock(int a);
    void check();
};
