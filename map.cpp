#include "map.h"
#include "util.h"

Map::Map(){
    const char *r[16]={
        "################################",
        "###^^^^^^^^^^^^^^^^^^^^^^^^^^^##",
        "###^^^^^^^^^^^^^^^^^^^^^^^^^^X##",
        "######k######################=##",
        "#::::::::::::~~:::::::::::G+==##",
        "#::::::::::::~~::##:::#:===#####",
        "#::#:##::::#:~~::::#::#:=::#####",
        "#::::#:::::::~~:::::#:::=::#####",
        "#::::::::::::~~::=======R:######",
        "#:::#::::#:::~~::=::::::::######",
        "#::::::::##::~~::=::##:::::#####",
        "#::::::::::::~~::A:::::#:#:#####",
        "#::C::::::::#~~:#::::##::#:#####",
        "#::::::##::::~~::::#:S:::::#####",
        "#::::::::::::~~::::#:::::::#####",
        "################################"};
    rep(i,16) pb(g,string(r[i]));
    h=sz(g);w=sz(g[0]);
    rep(i,nsite) sx[i]=sy[i]=1;
    rep(j,h) rep(i,w){
        int k=mark(i,j);
        if(k>=0) sx[k]=i,sy[k]=j;
    }
}

char Map::at(int x,int y){
    if(x<0||y<0||x>=w||y>=h) return '#';
    return g[y][x];
}

int Map::zone(int x,int y){
    char c=at(x,y);
    if(c==':') return zforest;
    if(c=='~') return zriver;
    if(c=='=') return zroad;
    if(c=='^'||c=='k') return zmount;
    return -1;
}

int Map::mark(int x,int y){
    char c=at(x,y);
    if(c=='C') return scrash;
    if(c=='A') return scamp;
    if(c=='S') return sstore;
    if(c=='R') return sres;
    if(c=='G') return sgate;
    if(c=='X') return sradio;
    return -1;
}

string Map::name(int x,int y){
    int k=mark(x,y);
    if(k>=0) return sitename(k);
    char c=at(x,y);
    if(c==':') return "Forest";
    if(c=='~') return "River";
    if(c=='=') return "Old Road";
    if(c=='^'||c=='k') return "Mountain Trail";
    if(c=='+') return "Security Gate";
    return "Unknown";
}

void Map::look(Player &p){
    rep(k,nsite){
        int dx=sx[k]-p.x,dy=sy[k]-p.y;
        if(dx<0) dx=-dx;
        if(dy<0) dy=-dy;
        if(dx<=3&&dy<=3&&!p.fl[fdsc+k]){
            p.fl[fdsc+k]=1;
            if(k!=scrash) cout<<"\nYou can see the "<<sitename(k)<<" nearby.\n";
        }
    }
}

void Map::show(Player &p){
    cout<<"\n";
    title("ISLAND MAP");
    rep(j,h){
        rep(i,w){
            char c=g[j][i];
            int k=mark(i,j);
            if(k>=0&&!p.fl[fdsc+k]) c='?';
            if(c=='+'&&p.fl[fgate]) c='=';
            if(i==p.x&&j==p.y) c='@';
            cout<<c<<' ';
        }
        cout<<"\n";
    }
    cout<<"\n@ You   C Crash Site   A Camp   S Storage\n";
    cout<<"R Research Center   G Gate   X Radio Station\n";
    cout<<": Forest   ~ River   = Old Road   ^ Mountain\n";
    cout<<"k Steep rocks   + Closed gate   # Wall   ? Unknown\n";
}
