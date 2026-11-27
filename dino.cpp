#include "dino.h"
#include "quest.h"
#include "util.h"

Dino::Dino(){
    name=verb="";
    id=carn=size=hp=mxhp=spd=atk=def=sight=hear=aggr=sta=mxsta=bleed=leg=0;
    st=dwander;dist=30;
}

Dino::Dino(int k){
    *this=Dino();
    id=k;
    switch(k){
    case compy:name="Compsognathus";carn=1;size=1;mxhp=12;spd=12;atk=4;def=0;sight=5;hear=6;aggr=35;mxsta=40;bleed=30;leg=0;verb="bites you";break;
    case raptor:name="Velociraptor";carn=1;size=2;mxhp=45;spd=15;atk=14;def=2;sight=8;hear=9;aggr=60;mxsta=70;bleed=50;leg=10;verb="slashes you";break;
    case deino:name="Deinonychus";carn=1;size=2;mxhp=60;spd=13;atk=18;def=3;sight=7;hear=8;aggr=65;mxsta=60;bleed=55;leg=15;verb="slashes you";break;
    case trex:name="Tyrannosaurus rex";carn=1;size=4;mxhp=260;spd=12;atk=60;def=10;sight=8;hear=9;aggr=75;mxsta=50;bleed=60;leg=40;verb="bites you";break;
    case trike:name="Triceratops";carn=0;size=3;mxhp=220;spd=7;atk=40;def=12;sight=5;hear=5;aggr=25;mxsta=40;bleed=30;leg=50;verb="hits you with its horns";break;
    case stego:name="Stegosaurus";carn=0;size=3;mxhp=160;spd=5;atk=42;def=10;sight=4;hear=5;aggr=20;mxsta=30;bleed=70;leg=30;verb="hits you with its tail";break;
    case anky:name="Ankylosaurus";carn=0;size=3;mxhp=190;spd=4;atk=30;def=22;sight=4;hear=5;aggr=5;mxsta=30;bleed=10;leg=60;verb="hits you with its tail club";break;
    case para:name="Parasaurolophus";carn=0;size=3;mxhp=130;spd=9;atk=20;def=6;sight=6;hear=8;aggr=10;mxsta=50;bleed=5;leg=40;verb="kicks you";break;
    case gally:name="Gallimimus";carn=0;size=2;mxhp=50;spd=18;atk=8;def=2;sight=8;hear=7;aggr=0;mxsta=80;bleed=0;leg=10;verb="kicks you";break;
    default:name="Brachiosaurus";carn=0;size=4;mxhp=600;spd=3;atk=70;def=15;sight=4;hear=4;aggr=0;mxsta=20;bleed=0;leg=70;verb="steps on you";
    }
    hp=mxhp;sta=mxsta;
}

string Dino::say(){
    switch(st){
    case dwander:return "It walks slowly.";
    case dfeed:return "It is eating.";
    case drest:return "It is resting.";
    case dalert:return "It looks around. It may have heard you.";
    case dinvest:return "It walks toward the sound.";
    case dflee:return "It runs away.";
    case dchase:return "It is chasing you!";
    case dattack:return "It attacks!";
    }
    return "It is angry. It is ready to fight.";
}

string Dino::tip(){
    switch(id){
    case compy:return "Small and quick. It bites, but it is not strong.";
    case raptor:return "Fast, with sharp claws. Do not run. Stay calm.";
    case deino:return "A medium meat eater with strong claws. Stay away.";
    case trex:return "The biggest meat eater here. Stay quiet and stay far.";
    case trike:return "A plant eater. It will fight if you get too close.";
    case stego:return "A plant eater. Watch its spiked tail.";
    case anky:return "A plant eater with heavy armor. It will not hunt you.";
    case para:return "A plant eater. Its call can bring hunters.";
    case gally:return "A very fast plant eater. It runs from people.";
    }
    return "A giant plant eater. It is calm. Do not stand under it.";
}

Dino wild(int zone){
    static const int w[5][ndino]={
        {18,12,8,2,8,8,6,12,22,4},
        {8,8,6,5,14,6,4,20,12,14},
        {8,8,8,8,15,8,8,10,25,2},
        {25,20,12,3,5,5,15,5,10,0},
        {50,30,20,0,0,0,0,0,0,0}
    };
    int z=zone<0||zone>4?0:zone;
    int s=0,sp=0;
    rep(i,ndino) s+=w[z][i];
    int k=rnd(1,s);
    rep(i,ndino){
        if(k<=w[z][i]){sp=i;break;}
        k-=w[z][i];
    }
    Dino d(sp);
    int r=rnd(1,100);
    if(d.carn){
        if(r<=34) d.st=dwander;
        else if(r<=54) d.st=drest;
        else if(r<=72) d.st=dfeed;
        else if(r<=86) d.st=dalert;
        else d.st=dinvest;
    }
    else{
        if(r<=40) d.st=dfeed;
        else if(r<=80) d.st=dwander;
        else d.st=drest;
    }
    d.dist=z==4?rnd(10,18):(d.carn?rnd(18,40):rnd(25,45));
    if(d.st==dinvest) d.dist=rnd(14,30);
    if(d.st==dalert&&d.carn) d.dist=rnd(14,26);
    return d;
}
