#include "player.h"
#include "util.h"

struct Rec
{
    int out,qty,tm,in[3],iq[3];
    bool cut;
};

Rec rec(int r)
{
    Rec x;
    x.out=x.qty=x.tm=0;
    rep(i,3) x.in[i]=-1,x.iq[i]=0;
    x.cut=0;
    switch(r)
    {
    case rspear:x.out=ispear;x.qty=1;x.tm=20;x.in[0]=iwood;x.iq[0]=1;x.in[1]=irope;x.iq[1]=1;x.cut=1;break;
    case rbow:x.out=ibow;x.qty=1;x.tm=30;x.in[0]=iwood;x.iq[0]=2;x.in[1]=irope;x.iq[1]=1;x.cut=1;break;
    case rbandage:x.out=ibandage;x.qty=1;x.tm=10;x.in[0]=icloth;x.iq[0]=2;break;
    case rkit:x.out=ikit;x.qty=1;x.tm=15;x.in[0]=ibandage;x.iq[0]=2;x.in[1]=ipills;x.iq[1]=1;x.in[2]=icloth;x.iq[2]=1;break;
    case rfire:x.out=ifire;x.qty=1;x.tm=10;x.in[0]=iwood;x.iq[0]=2;x.in[1]=imatches;x.iq[1]=1;break;
    case rshelter:x.out=ishelter;x.qty=1;x.tm=30;x.in[0]=iwood;x.iq[0]=3;x.in[1]=icloth;x.iq[1]=2;x.in[2]=irope;x.iq[2]=1;x.cut=1;break;
    case rcooked:x.out=icooked;x.qty=1;x.tm=10;x.in[0]=iraw;x.iq[0]=1;x.in[1]=iwood;x.iq[1]=1;x.in[2]=imatches;x.iq[2]=1;break;
    default:x.out=iradio;x.qty=1;x.tm=30;x.in[0]=imetal;x.iq[0]=1;x.in[1]=iparts;x.iq[1]=1;
    }
    return x;
}

string slot(Item &it)
{
    if(it.id<0) return "None";
    string s=it.name;
    if(it.dmg>0) s+=" (Damage "+num(it.dmg)+")";
    if(it.prot>0) s+=" (Protection "+num(it.prot)+")";
    if(it.cap>0) s+=" (Carry +"+num(it.cap)+")";
    return s;
}

Player::Player()
{
    name=cause=note="";
    hp=maxhp=100;sta=maxsta=100;hunger=thirst=0;lvl=1;xp=credits=0;
    bleed=leg=sick=0;
    x=y=1;dg=-1;steps=0;
    day=1;tm=510;hacc=30;wx=0;
    rep(i,nfac) prog[i]=fdone[i]=0;
    rep(i,nsv) svs[i]=vmiss,svt[i]=0;
    rep(i,nfl) fl[i]=0;
    rep(i,ncnt) cnt[i]=0;
    rep(i,nclue) clue[i]=0;
    rep(i,nach) ach[i]=0;
    rep(i,ndino) seen[i]=0;
    qs=getquests();
}

void Player::make(string n)
{
    *this=Player();
    name=n;
    hp=85;sta=70;hunger=20;thirst=35;
    wep=Item(isknife);
    inv.add(Item(iknife));
}

int Player::weight(){return inv.weight();}
int Player::cap(){return 25+pck.cap+(lvl-1)*2;}
int Player::need(){return 25*lvl*(lvl+1);}
int Player::clk(){return (day-1)*1440+tm;}
int Player::armor(){return vst.prot;}

int Player::stamax()
{
    int m=maxsta;
    if(hunger>70) m-=15;
    if(thirst>70) m-=15;
    if(leg) m-=10;
    if(sick) m-=10;
    return m<20?20:m;
}

void Player::adv(int m)
{
    tm+=m;hacc+=m;
    while(hacc>=60){hacc-=60;hourly();}
    while(tm>=1440)
    {
        tm-=1440;day++;
        int r=rnd(1,100);
        wx=r<=25?0:(r<=60?1:2);
    }
}

void Player::hourly()
{
    int ph=hunger,pt=thirst;
    hunger+=2;thirst+=3;
    if(hunger>100) hunger=100;
    if(thirst>100) thirst=100;
    if(ph<50&&hunger>=50) note+="You feel hungry.\n";
    if(pt<50&&thirst>=50) note+="You feel thirsty.\n";
    if(ph<80&&hunger>=80) note+="You are very hungry. You feel weak.\n";
    if(pt<80&&thirst>=80) note+="You are very thirsty. You feel weak.\n";
    if(bleed) hurt(3,"You lost too much blood.");
    if(thirst>=100) hurt(5,"You had no water for too long.");
    if(hunger>=100) hurt(3,"You had no food for too long.");
    if(sick) hurt(1,"You were too sick to go on.");
    if(hp>0&&!bleed&&hunger<60&&thirst<60&&hp<maxhp) hp++;
    if(sta>stamax()) sta=stamax();
    rep(k,nsv) if(svs[k]==vinj&&svt[k]>0&&clk()-svt[k]>=1800)
    {
        svs[k]=vdead;
        note+="You think of "+svname(k)+". You fear that help came too late.\n";
    }
}

void Player::rested(int m,int bonus)
{
    int r=25+bonus;
    if(skill(srest)) r=r*125/100;
    if(has(ibag)) r=r*120/100;
    if(hunger>70||thirst>70||sick) r/=2;
    if(leg) r=r*75/100;
    sta+=r*m/60;
    if(sta>stamax()) sta=stamax();
}

string Player::timestr()
{
    int h=tm/60,m=tm%60;
    string ap=h>=12?"PM":"AM";
    h%=12;
    if(h==0) h=12;
    return (h<10?"0":"")+num(h)+":"+(m<10?"0":"")+num(m)+" "+ap;
}

string Player::wxstr(){return wx==0?"Rain":(wx==1?"Cloudy":"Clear");}

string Player::mood()
{
    if(thirst>=90) return "Very thirsty";
    if(hunger>=90) return "Starving";
    if(thirst>70) return "Thirsty";
    if(hunger>70) return "Hungry";
    if(hp<30) return "Weak";
    return "Fine";
}

bool Player::dead(){return hp<=0;}
bool Player::has(int id){return inv.find(id)>=0||wep.id==id||pck.id==id||vst.id==id;}
int Player::have(int id){return inv.cnt(id)+(wep.id==id)+(pck.id==id)+(vst.id==id);}

bool Player::pay(int id,int q)
{
    if(inv.cnt(id)<q) return 0;
    rep(k,q) inv.remove(inv.find(id));
    return 1;
}

bool Player::take(Item it,int mode)
{
    it.q=1;
    if(weight()+it.wt<=cap())
    {
        inv.add(it);
        cout<<"You got "<<it.name<<".\n";
        onget(it.id,1);
        return 1;
    }
    if(mode==0){cout<<"You cannot carry "<<it.name<<". It is too heavy.\n";return 0;}
    cout<<"\nYou carry too much to take "<<it.name<<".\n";
    for(;;)
    {
        inv.show(cap());
        if(mode==2) cout<<"Pick something to drop.\n";
        else cout<<"Pick something to drop (0 to leave "<<it.name<<").\n";
        int c=ask(mode==2?1:0,inv.size());
        if(c==0){cout<<"You leave "<<it.name<<" here.\n";return 0;}
        if(inv.v[c-1].key){cout<<"You cannot drop that.\n";continue;}
        Item d=inv.drop(c-1);
        cout<<"You drop "<<d.name<<".\n";
        if(weight()+it.wt<=cap())
        {
            inv.add(it);
            cout<<"You got "<<it.name<<".\n";
            onget(it.id,1);
            return 1;
        }
    }
}

bool Player::give(int id,int q,int mode)
{
    bool ok=1;
    rep(k,q) if(!take(Item(id),mode)) ok=0;
    return ok;
}

void Player::addxp(int v)
{
    if(lvl>=maxlvl) return;
    xp+=v;
    while(lvl<maxlvl&&xp>=need()) up();
}

void Player::up()
{
    lvl++;
    maxsta+=5;maxhp+=2;
    sta+=10;
    if(sta>stamax()) sta=stamax();
    cout<<"\n*** LEVEL UP! ***\nYou reached level "<<lvl<<".\n";
    cout<<"Max stamina +5. Max health +2. You can carry more.\n";
    vector<Skill> v=getskills();
    rep(i,nskill) if(v[i].lvl==lvl) cout<<"New skill: "<<v[i].name<<"!\n";
}

void Player::heal(int v){hp+=v;if(hp>maxhp) hp=maxhp;}

void Player::hurt(int d,string why)
{
    hp-=d;
    if(hp<=0){hp=0;if(cause=="") cause=why;}
}

void Player::treat(int i)
{
    if(i<0||i>=inv.size()){cout<<"Invalid choice.\n";return;}
    Item it=inv.v[i];
    bool ok=(it.heal>0&&hp<maxhp)||((it.fx&1)&&bleed)||((it.fx&2)&&leg)||((it.fx&4)&&sick);
    if(!ok){cout<<"You do not need that now.\n";return;}
    inv.remove(i);
    int h=it.heal;
    if(skill(sfirst)) h=h*125/100;
    if(inparty(xjack)) h+=3;
    int b=hp;
    heal(h);
    cout<<"You use "<<it.name<<".";
    if(hp>b) cout<<" Health +"<<hp-b<<".";
    cout<<"\n";
    if((it.fx&1)&&bleed){bleed=0;cout<<"The bleeding stops.\n";}
    if((it.fx&2)&&leg){leg=0;cout<<"Your leg feels better.\n";}
    if((it.fx&4)&&sick){sick=0;cout<<"You feel better.\n";}
    cnt[chelp]++;
    if(cnt[chelp]==1) addxp(8);
    adv(10);
}

void Player::eat(int i)
{
    if(i<0||i>=inv.size()){cout<<"Invalid choice.\n";return;}
    Item it=inv.v[i];
    if(it.eat>0&&it.dr==0&&hunger<10){cout<<"You are not hungry.\n";return;}
    if(it.dr>0&&it.eat==0&&thirst<10){cout<<"You are not thirsty.\n";return;}
    inv.remove(i);
    hunger-=it.eat;thirst-=it.dr;
    if(hunger<0) hunger=0;
    if(thirst<0) thirst=0;
    cout<<"You use "<<it.name<<". ";
    if(it.eat>0) cout<<"Hunger -"<<it.eat<<". ";
    if(it.dr>0) cout<<"Thirst -"<<it.dr<<". ";
    cout<<"\n";
    if(it.id==iraw&&chance(35)){sick=1;cout<<"The raw meat makes you sick.\n";}
    adv(10);
}

void Player::eatmenu()
{
    for(;;)
    {
        cout<<"\n";
        title("EAT OR DRINK");
        cout<<"Hunger: "<<hunger<<"/100  Thirst: "<<thirst<<"/100\n\n";
        int c=0;
        rep(i,inv.size())
        {
            Item &it=inv.v[i];
            if(it.type==tfood||it.type==tdrink)
            {
                cout<<padl(num(i+1),2)<<". "<<pad(it.name+" x"+num(it.q),24)<<it.info()<<"\n";
                c++;
            }
        }
        if(c==0){cout<<"You have no food or water.\n";return;}
        cout<<" 0. Back\n";
        int k=ask(0,inv.size());
        if(k==0) return;
        if(inv.v[k-1].type!=tfood&&inv.v[k-1].type!=tdrink){cout<<"You cannot eat or drink that.\n";continue;}
        eat(k-1);
        if(hp<=0) return;
    }
}

bool Player::equip(int i)
{
    if(i<0||i>=inv.size()){cout<<"Invalid choice.\n";return 0;}
    Item it=inv.v[i],old;
    if(it.type!=tweapon&&it.type!=tgear){cout<<"You cannot equip that.\n";return 0;}
    inv.remove(i);
    if(it.type==tweapon){old=wep;wep=it;}
    else if(it.cap>0){old=pck;pck=it;}
    else{old=vst;vst=it;}
    if(old.id>=0) inv.add(old);
    cout<<"You equip "<<it.name<<".\n";
    return 1;
}

bool Player::unequip(int s)
{
    Item *it=&vst;
    if(s==1) it=&wep;
    else if(s==2) it=&pck;
    if(it->id<0){cout<<"Nothing is equipped there.\n";return 0;}
    if(it==&pck&&weight()+it->wt>cap()-it->cap){cout<<"You carry too much to take off the backpack.\n";return 0;}
    inv.add(*it);
    cout<<"You take off "<<it->name<<".\n";
    *it=Item();
    return 1;
}

int Player::use(int i)
{
    if(i<0||i>=inv.size()){cout<<"Invalid choice.\n";return 0;}
    Item it=inv.v[i];
    if(it.type==tmed){treat(i);return 1;}
    if(it.type==tfood||it.type==tdrink){eat(i);return 1;}
    if(it.type==tweapon||it.type==tgear){equip(i);return 0;}
    if(it.id==iradio){radiohint();return 1;}
    if(it.id==ifire||it.id==ishelter||it.id==itent||it.id==ibag){cout<<"Use this when you rest. Choose Rest in the main menu.\n";return 0;}
    cout<<it.name<<": "<<it.info()<<"\n";
    return 0;
}

void Player::bag()
{
    while(1)
    {
        cout<<"\n";
        title("INVENTORY");
        cout<<"Weapon:   "<<slot(wep)<<"\n";
        cout<<"Backpack: "<<slot(pck)<<"\n";
        cout<<"Gear:     "<<slot(vst)<<"\n\n";
        inv.show(cap());
        cout<<"\n1. Use / Equip\n2. Unequip\n3. Drop\n4. Sort\n0. Back\n";
        int c=ask(0,4);
        if(c==0) return;
        if(c==4){inv.sort();cout<<"Inventory sorted.\n";}
        else if(c==2)
        {
            cout<<"\n1. Weapon\n2. Backpack\n3. Gear\n0. Back\n";
            int s=ask(0,3);
            if(s>0) unequip(s);
        }
        else
        {
            if(inv.size()==0){cout<<"Your inventory is empty.\n";continue;}
            cout<<"Enter the item number (0 to cancel).\n";
            int k=ask(0,inv.size());
            if(k==0) continue;
            if(c==1){use(k-1);if(hp<=0) return;}
            else
            {
                if(inv.v[k-1].key){cout<<"You cannot drop that.\n";continue;}
                Item d=inv.remove(k-1);
                cout<<"You drop "<<d.name<<".\n";
            }
        }
    }
}

bool Player::dorec(int r)
{
    Rec z=rec(r);
    if(z.cut&&!(has(iknife)||has(isknife)||has(iaxe))){cout<<"You need a knife or an axe.\n";return 0;}
    int nd[3];
    rep(i,3) nd[i]=z.iq[i];
    if(r==rradio&&inparty(xalex)) nd[0]=0;
    bool ok=1;
    rep(i,3) if(z.in[i]>=0&&inv.cnt(z.in[i])<nd[i])
    {
        cout<<"You need "<<nd[i]<<" "<<Item(z.in[i]).name<<". You have "<<inv.cnt(z.in[i])<<".\n";
        ok=0;
    }
    if(!ok) return 0;
    int net=Item(z.out).wt*z.qty;
    rep(i,3) if(z.in[i]>=0) net-=Item(z.in[i]).wt*nd[i];
    if(net>0&&weight()+net>cap()){cout<<"You cannot carry the result. Drop something first.\n";return 0;}
    if(r==rradio&&inparty(xalex)) cout<<"Alex helps you. You do not need Metal Parts.\n";
    rep(i,3) if(z.in[i]>=0) pay(z.in[i],nd[i]);
    adv(skill(scraft)?z.tm/2:z.tm);
    rep(k,z.qty){inv.add(Item(z.out));cout<<"You got "<<Item(z.out).name<<".\n";onget(z.out,1);}
    cnt[ccraft]++;
    if(cnt[ccraft]<=8) addxp(5);
    oncraft(z.out);
    return 1;
}

void Player::craft()
{
    for(;;)
    {
        cout<<"\n";
        title("CRAFTING");
        rep(r,nrec)
        {
            Rec z=rec(r);
            string s;
            rep(i,3) if(z.in[i]>=0)
            {
                if(sz(s)) s+=", ";
                s+=Item(z.in[i]).name+" "+num(z.iq[i]);
            }
            if(z.cut) s+=" (needs a knife)";
            cout<<r+1<<". "<<pad(Item(z.out).name,16)<<s<<"\n";
        }
        cout<<"0. Back\n";
        int c=ask(0,nrec);
        if(c==0) return;
        if(dorec(c-1)&&hp<=0) return;
    }
}

void Player::scene(string ttl,string loc,string txt)
{
    cout<<"\n";
    title(ttl);
    cout<<"\nName: "<<name<<"\n\n";
    cout<<"Health: "<<hp<<"/"<<maxhp<<"\n";
    cout<<"Stamina: "<<sta<<"/"<<stamax()<<"\n";
    cout<<"Hunger: "<<hunger<<"/100\n";
    cout<<"Thirst: "<<thirst<<"/100\n";
    if(bleed||leg||sick)
    {
        cout<<"Injuries:";
        if(bleed) cout<<" Bleeding";
        if(leg) cout<<" Hurt leg";
        if(sick) cout<<" Sick";
        cout<<"\n";
    }
    cout<<"\nLocation: "<<loc<<"\n";
    cout<<"Weather: "<<wxstr()<<"\n";
    cout<<"Time: "<<timestr()<<"\n";
    cout<<"Day: "<<day<<"\n\n";
    if(sz(txt)) cout<<txt<<"\n";
}

void Player::show(string loc)
{
    cout<<"\n";
    title("STATUS");
    cout<<"Name:       "<<name<<"\n";
    cout<<"Health:     "<<hp<<" / "<<maxhp<<"\n";
    cout<<"Stamina:    "<<sta<<" / "<<stamax()<<"\n";
    cout<<"Hunger:     "<<hunger<<" / 100\n";
    cout<<"Thirst:     "<<thirst<<" / 100\n";
    cout<<"You feel:   "<<mood()<<"\n";
    cout<<"Level:      "<<lvl<<"\n";
    if(lvl>=maxlvl) cout<<"XP:         MAX\n";
    else cout<<"XP:         "<<xp<<" / "<<need()<<"\n";
    cout<<"Location:   "<<loc<<"\n";
    cout<<"Weight:     "<<weight()<<" / "<<cap()<<"\n";
    cout<<"Weapon:     "<<slot(wep)<<"\n";
    cout<<"Backpack:   "<<slot(pck)<<"\n";
    cout<<"Gear:       "<<slot(vst)<<"\n";
    cout<<"Injuries:   ";
    if(!bleed&&!leg&&!sick) cout<<"None";
    if(bleed) cout<<"Bleeding ";
    if(leg) cout<<"Hurt leg ";
    if(sick) cout<<"Sick";
    cout<<"\n";
    cout<<"Credits:    "<<credits<<"\n";
    cout<<"With you:   ";
    int c=0;
    rep(k,nsv) if(svs[k]==valive){cout<<(c?", ":"")<<svname(k);c++;}
    if(!c) cout<<"Nobody";
    cout<<"\n";
}

void Player::skills()
{
    vector<Skill> v=getskills();
    cout<<"\n";
    title("SKILLS");
    cout<<"Level: "<<lvl<<"\n\n";
    rep(i,nskill)
    {
        cout<<i+1<<". "<<pad(v[i].name,18)<<(lvl>=v[i].lvl?"[Learned]":"[Level "+num(v[i].lvl)+"]")<<"\n";
        cout<<"   "<<v[i].desc<<"\n";
    }
}

void Player::quests()
{
    int c=0;
    rep(i,sz(qs)) if(qs[i].done) c++;
    cout<<"\n";
    title("QUESTS ("+num(c)+"/"+num(sz(qs))+" done)");
    rep(pass,2)
    {
        cout<<(pass?"\nSide objectives\n":"Main objectives\n");
        rep(i,sz(qs)) if(qs[i].maj==(pass==0))
        {
            Quest &q=qs[i];
            int cur=q.cur>q.req?q.req:q.cur;
            cout<<(q.done?"[X] ":"[ ] ")<<q.name;
            if(q.req>1) cout<<"  ("<<cur<<"/"<<q.req<<")";
            cout<<"\n    "<<q.desc<<"\n";
        }
    }
}

void Player::achs()
{
    int c=0;
    rep(i,nach) if(ach[i]) c++;
    cout<<"\n";
    title("ACHIEVEMENTS ("+num(c)+"/"+num(nach)+")");
    rep(i,nach) cout<<(ach[i]?"[X] ":"[ ] ")<<pad(achname(i),17)<<achdesc(i)<<"\n";
}

bool Player::skill(int k){return lvl>=getskills()[k].lvl;}
bool Player::inparty(int k){return svs[k]==valive;}

int Player::party()
{
    int c=0;
    rep(k,nsv) if(svs[k]==valive) c++;
    return c;
}

void Player::talk(int k)
{
    cout<<"\n"<<svname(k)<<": \"";
    if(k==xjack)
    {
        if(!qs[4].done) cout<<"We should reach the Research Center. Follow the Old Road past the camp.";
        else if(!fl[fpower]) cout<<"The generator needs Fuel. Alex or some Metal Parts can fix the pump.";
        else cout<<"Stay calm and stay quiet. We are close now.";
    }
    else if(k==xsarah) cout<<"Do not run from fast hunters. Hide or use fire. A big hunter gets tired fast.";
    else if(k==xalex) cout<<"I can fix the generator and the radio. We need Fuel, Metal Parts and Radio Parts.";
    else if(k==xemily) cout<<"Gallimimus run from people. Brachiosaurus ignore you. Triceratops fight if you come close.";
    else cout<<(fl[fcode]?"The gate needs power and a repair. I know the code.":"The gate needs power. Please be careful.");
    cout<<"\"\n";
}

void Player::crew()
{
    for(;;)
    {
        cout<<"\n";
        title("SURVIVORS");
        rep(k,nsv)
        {
            string s;
            switch(svs[k])
            {
            case vmiss:s="Missing";break;
            case vinj:s="Needs help";break;
            case valive:s="With you";break;
            case vsafe:s="Safe";break;
            default:s="Dead";
            }
            cout<<k+1<<". "<<pad(svname(k),18)<<pad(svrole(k),24)<<s<<"\n";
        }
        cout<<"\nTalk to someone (1-5), or 0 to go back.\n";
        int c=ask(0,nsv);
        if(c==0) return;
        if(svs[c-1]!=valive){cout<<"That person is not with you.\n";continue;}
        talk(c-1);
    }
}

void Player::journal()
{
    for(;;)
    {
        cout<<"\n";
        title("NOTES");
        int c=0;
        rep(i,nclue) if(clue[i]){cout<<padl(num(i+1),2)<<". "<<cluename(i)<<"\n";c++;}
        if(c==0){cout<<"You have no notes yet.\n";return;}
        cout<<" 0. Back\n";
        int k=ask(0,nclue);
        if(k==0) return;
        if(!clue[k-1]){cout<<"You have not found that note.\n";continue;}
        cout<<"\n"<<cluename(k-1)<<":\n\""<<cluetext(k-1)<<"\"\n";
    }
}

void Player::radiohint()
{
    cout<<"\nYou turn on the radio. It hisses. A weak voice speaks:\n\"";
    if(!fl[fwatr]) cout<<"Find water first. The river is east of the crash site.";
    else if(!qs[4].done) cout<<"Follow the Old Road to the Research Center. Stay quiet near big animals.";
    else if(!fl[fpower]) cout<<"The generator at the Research Center needs 2 Fuel. Spare Fuel is in the tunnel by the old camp.";
    else if(!fl[fgate]) cout<<"The gate needs power and a key or a code. Check the guard post.";
    else if(!qs[7].done) cout<<"The radio station is past the gate. Bring this radio.";
    else cout<<"Connect this radio at the station and send the signal.";
    cout<<"\"\n";
}

void Player::helped()
{
    cnt[chelp]++;
    ondo(ahelp);
    addxp(10);
}

void Player::newclue(int k)
{
    if(clue[k]) return;
    clue[k]=1;
    cout<<"\nNew note: "<<cluename(k)<<"\n\""<<cluetext(k)<<"\"\n";
    addxp(10);
}

void Player::bump(int i,int n)
{
    qs[i].cur+=n;
    if(qs[i].cur>=qs[i].req) finish(i);
}

void Player::onvisit(int s)
{
    rep(i,sz(qs)) if(!qs[i].done&&qs[i].type==qvisit&&qs[i].tg==s) bump(i,1);
}

void Player::onget(int id,int q)
{
    if(Item(id).type==tfood) cnt[cfood]+=q;
    rep(i,sz(qs)) if(!qs[i].done&&qs[i].type==qget&&(qs[i].tg==id||(qs[i].tg==-1&&Item(id).type==tfood))) bump(i,q);
}

void Player::oncraft(int id)
{
    rep(i,sz(qs)) if(!qs[i].done&&qs[i].type==qcraft&&qs[i].tg==id) bump(i,1);
}

void Player::onfind(int k)
{
    rep(i,sz(qs)) if(!qs[i].done&&qs[i].type==qfind&&(qs[i].tg==-1||qs[i].tg==k)) bump(i,1);
}

void Player::ondo(int a)
{
    rep(i,sz(qs)) if(!qs[i].done&&qs[i].type==qdo&&qs[i].tg==a) bump(i,1);
}

void Player::finish(int i)
{
    qs[i].done=1;
    cout<<"\n*** OBJECTIVE DONE: "<<qs[i].name<<" ***\n";
    cout<<"Reward: "<<qs[i].rxp<<" XP";
    if(qs[i].rcr>0) cout<<", "<<qs[i].rcr<<" credits";
    if(qs[i].ritem>=0) cout<<", "<<qs[i].rq<<" "<<Item(qs[i].ritem).name;
    cout<<"\n";
    credits+=qs[i].rcr;
    addxp(qs[i].rxp);
    if(qs[i].ritem>=0) give(qs[i].ritem,qs[i].rq,0);
}

void Player::unlock(int a)
{
    if(a<0||a>=nach||ach[a]) return;
    ach[a]=1;
    cout<<"\n*** ACHIEVEMENT: "<<achname(a)<<" ***\n";
}

void Player::check()
{
    if(steps>=10) unlock(afirst);
    int f=0;
    rep(k,nsv) if(svs[k]!=vmiss) f++;
    if(f==nsv) unlock(ateam);
    if(cnt[chelp]>=1) unlock(afirstaid);
    if(inv.size()>=8) unlock(asupplies);
    if(cnt[ctrack]>=3) unlock(atracks);
    if(clue[knote1]&&clue[knote2]&&clue[knote3]) unlock(anotes);
    if(has(iradio)) unlock(aradio);
    if(day>=3) unlock(asurvivor);
    if(cnt[chide]>=3) unlock(aquiet);
    if(cnt[cescape]>=1) unlock(aclose);
    if(fl[fcamp]) unlock(acampb);
}
