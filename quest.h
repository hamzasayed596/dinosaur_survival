#pragma once
#include <string>
#include <vector>
using namespace std;

enum{scrash,scamp,sstore,sres,sgate,sradio,nsite};
enum{xjack,xsarah,xalex,xemily,xmark,nsv};
enum{vmiss,vinj,valive,vsafe,vdead};
enum{fbuild,fstore,ftunnel,fsec,nfac};
enum{zforest,zriver,zroad,zmount,zfac};
enum{qvisit,qget,qcraft,qfind,qdo};
enum{adrink,apower,agate,asignal,abag,ahelp,acamp};
enum{afirst,ateam,afirstaid,asupplies,atracks,anotes,aradio,asurvivor,arescue,aquiet,aclose,acampb,nach};
enum{kmsg1,ksec1,kmaint1,knote1,knote2,knote3,kletter,kmap,ksec2,kmsg2,kmaint2,kmemo,nclue};

class Quest{
public:
    string name,desc;
    int type,tg,req,cur,rxp,ritem,rq,rcr;
    bool done,maj;
    Quest();
    Quest(string n,string d,int t,int g,int r,int x,int it,int q,int cr,bool m);
};

vector<Quest> getquests();
string achname(int i);
string achdesc(int i);
string cluename(int i);
string cluetext(int i);
string svname(int i);
string svrole(int i);
string sitename(int i);
