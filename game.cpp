#include "game.h"
#include "util.h"

int facsite(int f){return f==fbuild?sres:(f==fstore?sstore:(f==ftunnel?scamp:sgate));}

void Game::start()
{
    while(1)
    {
        cout<<"\n";
        title("DINOSAUR SURVIVAL");
        cout<<"\n1. New Game\n2. Load Game\n3. Exit\n";
        int c=ask(1,3);
        if(c==1){newgame();play();}
        else if(c==2){if(load()) play();}
        else{cout<<"\nStay safe out there.\n";return;}
    }
}

void Game::newgame()
{
    cout<<"\n";
    title("NEW GAME");
    string nm;
    for(;;)
    {
        cout<<"Enter your name: ";
        nm=trim(readline());
        if(nm.size()==0){cout<<"Invalid choice.\n";continue;}
        if(nm.size()>15) nm=nm.substr(0,15);
        break;
    }
    cout<<"\nYour rescue team flew to Northwood Island.\n";
    cout<<"A strong storm hit the island. The research center lost contact with the world.\n";
    cout<<"Your helicopter crashed in the bad weather.\n";
    cout<<"You are alive, but you are alone.\n\n";
    cout<<"Find food and water. Find your team.\n";
    cout<<"Fix a radio and reach the radio station to call for help.\n";
    cout<<"Dinosaurs live on this island. Stay quiet, hide, and plan well.\n\n";
    cout<<"Use Move to walk (W A S D). Use the menus to search, rest, eat and craft.\n";
    p.make(nm);
    p.x=m.sx[scrash];p.y=m.sy[scrash];
    p.fl[fdsc+scrash]=1;
    arrive(p,scrash);
    cont();
}

string Game::where()
{
    if(p.dg>=0)
    {
        Fac f=getfac(p.dg);
        int r=p.prog[p.dg];
        if(r>=f.n) r=f.n-1;
        return f.name+" (Room "+num(r+1)+"/"+num(f.n)+")";
    }
    return m.name(p.x,p.y);
}

string Game::banner()
{
    if(p.dg>=0) return upper(getfac(p.dg).name);
    return upper(m.name(p.x,p.y));
}

string Game::desc()
{
    string s;
    if(p.dg>=0) s="It is dark and quiet inside. Move slowly.";
    else
    {
        int z=m.zone(p.x,p.y);
        if(z==zforest) s="Tall trees block the light. You hear birds and moving branches.";
        else if(z==zriver) s="A clear river runs here. The bank is wet and full of tracks.";
        else if(z==zroad) s="An old road with cracks and weeds. There is little cover here.";
        else if(z==zmount) s="A narrow trail over rocks. The wind is strong.";
        else if(m.mark(p.x,p.y)>=0) s="You are at the "+m.name(p.x,p.y)+". Choose Look Around to see what you can do here.";
        else s="The gate is open.";
    }
    if(p.tm>=1200||p.tm<330) s+="\nIt is night. It is hard to see.";
    return s;
}

void Game::status()
{
    if(sz(p.note)){cout<<"\n"<<p.note;p.note="";}
    p.scene(banner(),where(),desc());
    cout<<"\n";
    if(p.dg>=0) cout<<"1. Go Deeper\n2. Leave the Area\n";
    else if(m.mark(p.x,p.y)>=0) cout<<"1. Look Around\n2. Move\n";
    else cout<<"1. Search the area\n2. Move\n";
    cout<<"3. Rest\n4. Eat or Drink\n5. Craft\n6. Inventory\n7. Check Status\n8. View Map\n9. Save Game\n0. Exit\n";
}

int Game::visit(int sid)
{
    int r;
    do
    {
        r=sitemenu(p,m,sid);
        if(r==ginv) p.bag();
        else if(r==gmap) m.show(p);
        else if(r==gsave) save();
        if(p.hp<=0) r=gdie;
    }
    while(r==gstay||r==ginv||r==gmap||r==gsave);
    return r;
}

void Game::explore()
{
    if(p.dg>=0){room(p);return;}
    int sid=m.mark(p.x,p.y);
    if(sid>=0){visit(sid);return;}
    int z=m.zone(p.x,p.y);
    if(z==zriver) rivermenu(p);
    else searcharea(p,z);
}

void Game::rest()
{
    int sid=p.dg>=0?-1:m.mark(p.x,p.y);
    int z=p.dg>=0?zfac:(sid>=0?sitezone(sid):m.zone(p.x,p.y));
    ::rest(p,z,sid);
}

void Game::leave()
{
    cout<<"\nLeave "<<getfac(p.dg).name<<"? Your progress is kept.\n1. Leave\n2. Stay\n";
    if(ask(1,2)==2) return;
    p.dg=-1;
    cout<<"You go back outside.\n";
}

int Game::step(int dx,int dy)
{
    int nx=p.x+dx,ny=p.y+dy;
    char c=m.at(nx,ny);
    if(c=='#'){cout<<"You cannot go that way.\n";return 1;}
    if(c=='+'&&!p.fl[fgate]){cout<<"The gate is closed. You cannot pass.\n";return 1;}
    int z=m.zone(nx,ny);
    int cost=1,mins=4;
    if(z==zforest){cost=2;mins=7;}
    else if(z==zriver){cost=3;mins=8;}
    else if(z==zmount){cost=4;mins=10;}
    if(c=='k')
    {
        if(!p.has(irope)){cout<<"The rocks are too steep. You need a Rope to climb.\n";return 1;}
        cost=6;mins=15;
    }
    if(z==zmount&&c!='k'&&!p.has(icompass)){cout<<"The trail is hard to follow. You need a Compass.\n";return 1;}
    if(p.wx==0) cost++;
    if(p.leg) cost+=2;
    if(p.weight()*10>p.cap()*8) cost++;
    if(p.sta<cost){cout<<"You are too tired. Rest first.\n";return 1;}
    p.x=nx;p.y=ny;
    p.steps++;
    p.sta-=cost;
    p.adv(mins);
    if(p.hp<=0) return 2;
    m.look(p);
    int sid=m.mark(nx,ny);
    if(sid>=0)
    {
        if(arrive(p,sid)||p.hp<=0) return 2;
        int r=visit(sid);
        if(r==gdie||r==gfin) return 2;
        return 1;
    }
    int ec=z==zroad?5:(z==zmount?6:(z==zriver?8:7));
    if(p.skill(strack)) ec=ec*7/10;
    if(p.tm>=1200||p.tm<330) ec=ec*3/2;
    if(chance(ec))
    {
        event(p,z);
        if(p.hp<=0) return 2;
        return 1;
    }
    return 0;
}

void Game::move()
{
    if(p.dg>=0){leave();return;}
    while(1)
    {
        m.show(p);
        cout<<"\nLocation: "<<m.name(p.x,p.y)<<"   Stamina: "<<p.sta<<"/"<<p.stamax()<<"\n";
        cout<<"Move with W A S D (several keys at once are fine). Q goes back.\n";
        cout<<"Move: ";
        string s=trim(readline());
        bool bad=sz(s)==0;
        rep(i,sz(s))
        {
            char c=s[i];
            if(c>='a'&&c<='z') c=c-'a'+'A';
            s[i]=c;
            if(c!='W'&&c!='A'&&c!='S'&&c!='D'&&c!='Q') bad=1;
        }
        if(bad){cout<<"Invalid choice.\n";continue;}
        rep(i,sz(s))
        {
            if(s[i]=='Q') return;
            int dx=0,dy=0;
            if(s[i]=='W') dy=-1;
            else if(s[i]=='S') dy=1;
            else if(s[i]=='A') dx=-1;
            else dx=1;
            int r=step(dx,dy);
            if(r==2||p.dg>=0||p.fl[fend]) return;
            if(r==1) break;
        }
    }
}

void Game::checkmenu()
{
    while(1)
    {
        cout<<"\n";
        title("CHECK STATUS");
        cout<<"1. Status\n2. Skills\n3. Quests\n4. Survivors\n5. Notes\n6. Achievements\n0. Back\n";
        int c=ask(0,6);
        if(c==0) return;
        if(c==1) p.show(where());
        else if(c==2) p.skills();
        else if(c==3) p.quests();
        else if(c==4) p.crew();
        else if(c==5) p.journal();
        else p.achs();
        if(c==1||c==2||c==3||c==6) cont();
    }
}

void Game::over()
{
    cout<<"\n";
    title("GAME OVER");
    cout<<(sz(p.cause)?p.cause:"You did not survive.")<<"\n";
    cout<<"You lasted "<<p.day<<" day(s) on Northwood Island.\n";
    cout<<"You can load a saved game from the main menu.\n";
    cont();
}

void Game::play()
{
    int sid=m.mark(p.x,p.y);
    if(sid>=0&&p.dg<0) visit(sid);
    while(1)
    {
        if(p.fl[fend]){cont();return;}
        if(p.hp<=0){over();return;}
        p.check();
        status();
        int c=ask(0,9);
        if(c==1) explore();
        else if(c==2) move();
        else if(c==3) rest();
        else if(c==4) p.eatmenu();
        else if(c==5) p.craft();
        else if(c==6) p.bag();
        else if(c==7) checkmenu();
        else if(c==8) m.show(p);
        else if(c==9) save();
        else
        {
            cout<<"\nReturn to the title screen? Unsaved progress will be lost.\n1. Yes\n2. No\n";
            if(ask(1,2)==1) return;
        }
    }
}

void Game::save()
{
    cout<<"\n";
    title("SAVE GAME");
    for(int i=1;i<=3;i++)
    {
        string t=slotinfo(i);
        if(t.size()==0) t="(empty)";
        cout<<i<<". Slot "<<i<<": "<<t<<"\n";
    }
    cout<<"0. Cancel\n";
    int c=ask(0,3);
    if(c==0) return;
    if(slotinfo(c).size()>0)
    {
        cout<<"Overwrite this save?\n1. Yes\n2. No\n";
        if(ask(1,2)==2) return;
    }
    if(savefile(p,c,where())) cout<<"Game saved to slot "<<c<<".\n";
    else cout<<"Could not write the save file.\n";
}

bool Game::load()
{
    cout<<"\n";
    title("LOAD GAME");
    bool any=0,old=0;
    for(int i=1;i<=3;i++)
    {
        int st=slotstate(i);
        string t=slotinfo(i);
        if(st==1) any=1;
        if(st==2) old=1;
        if(t.size()==0) t="(empty)";
        cout<<i<<". Slot "<<i<<": "<<t<<"\n";
    }
    if(!any)
    {
        if(old) cout<<"\nYour saves are from an older version of the game and cannot be used. Please start a new game.\n";
        else cout<<"\nNo saved games found.\n";
        return 0;
    }
    cout<<"0. Cancel\n";
    int c=ask(0,3);
    if(c==0) return 0;
    int st=slotstate(c);
    if(st==2){cout<<"This save is from an older version of the game. It cannot be used. Please start a new game.\n";return 0;}
    Player t;
    string loc;
    if(st!=1||!loadfile(t,c,loc)){cout<<"That slot is empty or the save file is damaged.\n";return 0;}
    p=t;
    char ch=m.at(p.x,p.y);
    if(ch=='#'||(ch=='+'&&!p.fl[fgate]))
    {
        p.x=m.sx[scrash];p.y=m.sy[scrash];
    }
    if(p.dg>=0&&m.mark(p.x,p.y)!=facsite(p.dg)) p.dg=-1;
    cout<<"\nGame loaded. Welcome back, "<<p.name<<".\n";
    return 1;
}
