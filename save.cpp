#include <fstream>
#include "save.h"
#include "util.h"

string slotfile(int s){return "slot"+num(s)+".sav";}

bool savefile(Player &p,int s,string loc){
    ofstream f(slotfile(s));
    if(!f) return 0;
    f<<"DSSAVE 1\n";
    f<<"name "<<p.name<<"\n";
    f<<"vitals "<<p.hp<<" "<<p.maxhp<<" "<<p.sta<<" "<<p.maxsta<<" "<<p.hunger<<" "<<p.thirst<<" "<<p.lvl<<" "<<p.xp<<" "<<p.credits<<"\n";
    f<<"inj "<<p.bleed<<" "<<p.leg<<" "<<p.sick<<"\n";
    f<<"time "<<p.day<<" "<<p.tm<<" "<<p.hacc<<" "<<p.wx<<"\n";
    f<<"pos "<<p.x<<" "<<p.y<<" "<<p.dg<<" "<<p.steps<<"\n";
    f<<"loc "<<loc<<"\n";
    f<<"prog";
    rep(i,nfac) f<<" "<<p.prog[i];
    f<<"\nfdone";
    rep(i,nfac) f<<" "<<p.fdone[i];
    f<<"\neq "<<p.wep.id<<" "<<p.pck.id<<" "<<p.vst.id<<"\n";
    f<<"inv "<<p.inv.size();
    rep(i,p.inv.size()) f<<" "<<p.inv.v[i].id<<" "<<p.inv.v[i].q;
    f<<"\nquests "<<sz(p.qs);
    rep(i,sz(p.qs)) f<<" "<<p.qs[i].cur<<" "<<(p.qs[i].done?1:0);
    f<<"\nsvs";
    rep(i,nsv) f<<" "<<p.svs[i];
    f<<"\nsvt";
    rep(i,nsv) f<<" "<<p.svt[i];
    f<<"\nclue";
    rep(i,nclue) f<<" "<<(p.clue[i]?1:0);
    f<<"\nach";
    rep(i,nach) f<<" "<<(p.ach[i]?1:0);
    f<<"\nfl";
    rep(i,nfl) f<<" "<<p.fl[i];
    f<<"\ncnt";
    rep(i,ncnt) f<<" "<<p.cnt[i];
    f<<"\nseen";
    rep(i,ndino) f<<" "<<(p.seen[i]?1:0);
    f<<"\nend\n";
    f.close();
    return !f.fail();
}

bool readlines(int s,vector<string> &l){
    ifstream f(slotfile(s));
    if(!f) return 0;
    string t;
    while(getline(f,t)) pb(l,trim(t));
    return 1;
}

int findkey(vector<string> &l,string k){
    rep(i,sz(l)){
        vector<string> v=split(l[i]);
        if(sz(v)&&v[0]==k) return i;
    }
    return -1;
}

bool nums(vector<string> &l,string k,int n,vector<int> &o){
    int i=findkey(l,k);
    if(i<0) return 0;
    vector<string> v=split(l[i]);
    if(sz(v)<n+1) return 0;
    o.clear();
    for(int j=1;j<sz(v);j++){
        if(!isint(v[j])) return 0;
        pb(o,toint(v[j]));
    }
    return 1;
}

bool inr(int v,int a,int b){return v>=a&&v<=b;}

bool loadfile(Player &p,int s,string &loc){
    vector<string> l;
    if(!readlines(s,l)) return 0;
    if(sz(l)<2||l[0]!="DSSAVE 1") return 0;
    if(findkey(l,"end")<0) return 0;
    Player t;
    vector<int> a;
    int i=findkey(l,"name");
    if(i<0||sz(l[i])<6) return 0;
    t.name=l[i].substr(5);
    i=findkey(l,"loc");
    loc="";
    if(i>=0&&sz(l[i])>4) loc=l[i].substr(4);
    if(!nums(l,"vitals",9,a)||sz(a)!=9) return 0;
    t.hp=a[0];t.maxhp=a[1];t.sta=a[2];t.maxsta=a[3];t.hunger=a[4];t.thirst=a[5];t.lvl=a[6];t.xp=a[7];t.credits=a[8];
    if(!inr(t.maxhp,1,999)||!inr(t.hp,1,t.maxhp)||!inr(t.maxsta,1,999)||!inr(t.sta,0,t.maxsta)) return 0;
    if(!inr(t.hunger,0,100)||!inr(t.thirst,0,100)||!inr(t.lvl,1,maxlvl)||t.xp<0||t.credits<0) return 0;
    if(!nums(l,"inj",3,a)||sz(a)!=3) return 0;
    rep(j,3) if(!inr(a[j],0,1)) return 0;
    t.bleed=a[0];t.leg=a[1];t.sick=a[2];
    if(!nums(l,"time",4,a)||sz(a)!=4) return 0;
    if(a[0]<1||!inr(a[1],0,1439)||!inr(a[2],0,59)||!inr(a[3],0,2)) return 0;
    t.day=a[0];t.tm=a[1];t.hacc=a[2];t.wx=a[3];
    if(!nums(l,"pos",4,a)||sz(a)!=4) return 0;
    if(!inr(a[2],-1,nfac-1)||a[3]<0) return 0;
    t.x=a[0];t.y=a[1];t.dg=a[2];t.steps=a[3];
    if(!nums(l,"prog",nfac,a)||sz(a)!=nfac) return 0;
    rep(j,nfac){if(!inr(a[j],0,8)) return 0;t.prog[j]=a[j];}
    if(!nums(l,"fdone",nfac,a)||sz(a)!=nfac) return 0;
    rep(j,nfac){if(!inr(a[j],0,1)) return 0;t.fdone[j]=a[j];}
    if(!nums(l,"eq",3,a)||sz(a)!=3) return 0;
    rep(j,3) if(!inr(a[j],-1,nitems-1)) return 0;
    if(a[0]>=0) t.wep=Item(a[0]);
    if(a[1]>=0) t.pck=Item(a[1]);
    if(a[2]>=0) t.vst=Item(a[2]);
    if(t.wep.id>=0&&t.wep.type!=tweapon) return 0;
    if(t.pck.id>=0&&(t.pck.type!=tgear||t.pck.cap<=0)) return 0;
    if(t.vst.id>=0&&(t.vst.type!=tgear||t.vst.cap>0)) return 0;
    if(!nums(l,"inv",1,a)) return 0;
    int n=a[0];
    if(n<0||n>60||sz(a)!=1+2*n) return 0;
    rep(j,n){
        int id=a[1+2*j],q=a[2+2*j];
        if(id<0||id>=nitems||q<1||q>99) return 0;
        Item it(id);
        if(!it.stack()&&q!=1) return 0;
        it.q=q;
        pb(t.inv.v,it);
    }
    if(!nums(l,"quests",1,a)) return 0;
    n=a[0];
    if(n!=sz(t.qs)||sz(a)!=1+2*n) return 0;
    rep(j,n){
        int c=a[1+2*j],d=a[2+2*j];
        if(c<0||!inr(d,0,1)) return 0;
        t.qs[j].cur=c;
        t.qs[j].done=d!=0;
    }
    if(!nums(l,"svs",nsv,a)||sz(a)!=nsv) return 0;
    rep(j,nsv){if(!inr(a[j],0,4)) return 0;t.svs[j]=a[j];}
    if(!nums(l,"svt",nsv,a)||sz(a)!=nsv) return 0;
    rep(j,nsv){if(a[j]<0) return 0;t.svt[j]=a[j];}
    if(!nums(l,"clue",nclue,a)||sz(a)!=nclue) return 0;
    rep(j,nclue) t.clue[j]=a[j]!=0;
    if(!nums(l,"ach",nach,a)||sz(a)!=nach) return 0;
    rep(j,nach) t.ach[j]=a[j]!=0;
    if(!nums(l,"fl",nfl,a)||sz(a)!=nfl) return 0;
    rep(j,nfl){if(!inr(a[j],0,9)) return 0;t.fl[j]=a[j];}
    if(!nums(l,"cnt",ncnt,a)||sz(a)!=ncnt) return 0;
    rep(j,ncnt){if(a[j]<0) return 0;t.cnt[j]=a[j];}
    if(!nums(l,"seen",ndino,a)||sz(a)!=ndino) return 0;
    rep(j,ndino) t.seen[j]=a[j]!=0;
    p=t;
    return 1;
}

int slotstate(int s){
    vector<string> l;
    if(!readlines(s,l)||sz(l)<1) return 0;
    if(l[0]=="DSSAVE 1"){
        Player t;
        string loc;
        return loadfile(t,s,loc)?1:0;
    }
    if(sz(l[0])>=6&&l[0].substr(0,6)=="DMSAVE") return 2;
    return 0;
}

string slotinfo(int s){
    int st=slotstate(s);
    if(st==2) return "Older save (not compatible)";
    if(st!=1) return "";
    Player t;
    string loc;
    loadfile(t,s,loc);
    return t.name+" - Level "+num(t.lvl)+" - Day "+num(t.day)+" - "+loc;
}
