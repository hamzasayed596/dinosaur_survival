#pragma once
#include <string>
using namespace std;

enum{compy,raptor,deino,trex,trike,stego,anky,para,gally,brachi,ndino};
enum{dwander,dfeed,drest,dalert,dinvest,dflee,dchase,dattack,ddefend};

class Dino{
public:
    string name,verb;
    int id,carn,size,hp,mxhp,spd,atk,def,sight,hear,aggr,sta,mxsta,bleed,leg;
    int st,dist;
    Dino();
    Dino(int k);
    string say();
    string tip();
};

Dino wild(int zone);
