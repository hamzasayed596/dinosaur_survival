#include "encounter.h"
#include "util.h"

Encounter::Encounter(Player &pl,Dino dd,int zn):p(pl){
    d=dd;zone=zn;
    hid=noise=turn=calm=lured=chased=called=lureduse=0;
    aware=d.st==dalert||d.st==dinvest||d.st==dchase||d.st==dattack||d.st==ddefend||d.st==dflee;
    if(d.st==dchase||d.st==dattack) chased=1;
}

int Encounter::cover(){return zone==zforest||zone==zfac?2:(zone==zriver||zone==zmount?1:0);}
int Encounter::psp(){
    int s=10;
    if(p.sta<20) s=6;
    if(p.leg) s-=3;
    if(p.hunger>80||p.thirst>80) s-=1;
    if(p.weight()*10>p.cap()*8) s-=1;
    return s<4?4:s;
}

int Encounter::notice(){
    if(lured>0) return 0;
    int c=8+d.sight*2+d.hear*2-d.dist*3/4+noise/2;
    if(d.carn) c+=3;
    if(p.tm>=1200||p.tm<330) c+=4;
    if(hid) c/=3;
    if(d.st==drest) c-=15;
    if(d.st==dfeed) c-=8;
    if(p.wx==0) c-=8;
    if(p.skill(squiet)) c-=8;
    if(p.inparty(xsarah)) c-=4;
    if(c<2) c=2;
    if(c>90) c=90;
    return c;
}

void Encounter::spot()
{
    aware=1;
    if(d.id==gally){d.st=dflee;cout<<"The "<<d.name<<" sees you and runs away.\n";return;}
    if(!d.carn)
    {
        if(d.aggr>0&&d.dist<=10&&rnd(1,100)<=d.aggr*2){d.st=ddefend;cout<<"The "<<d.name<<" sees you. It is angry!\n";}
        else{d.st=dalert;cout<<"The "<<d.name<<" lifts its head and looks at you.\n";}
        if(d.id==para&&!called){called=1;cout<<"It gives a loud call!\n";}
        return;
    }
    if(d.dist<=14&&rnd(1,100)<=d.aggr){d.st=dchase;chased=1;cout<<"The "<<d.name<<" sees you and attacks!\n";}
    else{d.st=dinvest;cout<<"The "<<d.name<<" smells you. It walks closer.\n";}
}

void Encounter::hit()
{
    int acc=d.carn?80:70;
    if(rnd(1,100)>acc){cout<<"The "<<d.name<<" misses you!\n";return;}
    int dm=d.atk*rnd(80,120)/100;
    dm=dm*(100-p.armor()*3)/100;
    if(dm<1) dm=1;
    p.hurt(dm,"A "+d.name+" killed you.");
    cout<<"The "<<d.name<<" "<<d.verb<<". Health -"<<dm<<".\n";
    if(!p.bleed&&rnd(1,100)<=d.bleed){p.bleed=1;cout<<"You are bleeding!\n";}
    if(!p.leg&&rnd(1,100)<=d.leg){p.leg=1;cout<<"Your leg is hurt!\n";}
    hid=0;
    p.sta-=5;
    if(p.sta<0) p.sta=0;
    if(!d.carn&&chance(60)){d.st=dalert;calm=0;cout<<"It stops and watches you.\n";}
}

void Encounter::react()
{
    if(lured>0)
    {
        lured--;
        d.st=lured==0?dwander:dfeed;
        if(noise>10) noise-=10; else noise=0;
        return;
    }
    int s=d.st;
    if(s==dwander||s==dfeed||s==drest)
    {
        if(rnd(1,100)<=notice()) spot();
        else if(s==dwander) d.dist+=rnd(-2,5);
        else if(chance(12)) d.st=dwander;
    }
    else if(s==dalert)
    {
        if(hid||noise<15) calm++;
        else calm=0;
        if(calm>=3){d.st=dwander;calm=0;cout<<"The "<<d.name<<" loses interest.\n";}
        else if(noise>=40||d.dist<=6)
        {
            if(d.carn){d.st=dinvest;cout<<"The "<<d.name<<" walks toward you.\n";}
            else if(rnd(1,100)<=d.aggr*2+10){d.st=ddefend;cout<<"The "<<d.name<<" gets angry!\n";}
        }
    }
    else if(s==dinvest)
    {
        if(hid)
        {
            if(chance(30)){d.st=dwander;d.dist+=10;cout<<"The "<<d.name<<" gives up and walks away.\n";}
            else if(d.dist<=6&&chance(25+d.hear*2)){d.st=dchase;chased=1;cout<<"The "<<d.name<<" finds you!\n";}
            else d.dist-=rnd(2,5);
        }
        else
        {
            d.dist-=rnd(4,8);
            if(d.dist<=8)
            {
                if(d.carn&&chance(d.aggr+20)){d.st=dchase;chased=1;cout<<"The "<<d.name<<" sees you and charges!\n";}
                else if(!d.carn) d.st=dalert;
            }
        }
        if(d.dist<1) d.dist=1;
    }
    else if(s==dchase||s==dattack)
    {
        if(d.sta<=0){d.st=dalert;calm=0;cout<<"The "<<d.name<<" is tired and stops.\n";}
        else
        {
            if(d.dist>2){d.dist-=d.spd;d.sta-=10;}
            if(d.dist<=2){d.dist=1;d.st=dattack;d.sta-=3;hit();}
            else d.st=dchase;
        }
    }
    else if(s==ddefend)
    {
        if(d.dist<=6)
        {
            if(chance(60)) hit();
            else cout<<"The "<<d.name<<" shakes its head. It warns you.\n";
        }
        else if(d.dist>=14){d.st=dalert;calm=0;}
    }
    else if(s==dflee) d.dist+=d.spd;
    if(d.st!=dchase&&d.st!=dattack&&d.sta<d.mxsta) d.sta+=4;
    if(noise>8) noise-=8;
    else noise=0;
}

void Encounter::show()
{
    cout<<"\n";
    line('-');
    cout<<d.name<<"    Distance: "<<d.dist<<" m\n";
    cout<<d.say()<<"\n";
    if(d.hp*100<d.mxhp*40) cout<<"It is badly hurt.\n";
    if(hid) cout<<"You are hiding.\n";
    if(turn==0&&p.inparty(xemily)) cout<<"Emily: "<<d.tip()<<"\n";
    cout<<"Health: "<<p.hp<<"/"<<p.maxhp<<"  Stamina: "<<p.sta<<"/"<<p.stamax()<<"\n";
    cout<<"1. Watch quietly\n2. Move Away\n3. Hide\n4. Run\n5. Use Item\n6. Use Tool\n7. Fight\n";
}

void Encounter::watch()
{
    noise=noise>5?noise-5:0;
    cout<<"You stay still and watch.\n";
}

void Encounter::moveaway()
{
    p.sta-=2;
    if(p.sta<0) p.sta=0;
    hid=0;
    if(d.st==dchase||d.st==dattack){cout<<"You step back, but it is too fast!\n";d.dist+=2;return;}
    d.dist+=aware?4:7;
    noise=noise>10?noise-10:0;
    noise+=3;
    cout<<"You walk away slowly and quietly.\n";
}

void Encounter::dohide()
{
    if(hid){cout<<"You are already hiding.\n";return;}
    int c=20+25*cover();
    if(p.skill(squiet)) c+=15;
    if(p.inparty(xsarah)) c+=10;
    if(p.wx==0) c+=5;
    if(d.dist<10) c-=25;
    if(d.st==dalert||d.st==dinvest) c-=15;
    if(d.st==dchase||d.st==dattack) c-=40;
    if(c<5) c=5;
    if(c>95) c=95;
    p.sta-=2;
    if(p.sta<0) p.sta=0;
    if(rnd(1,100)<=c)
    {
        hid=1;p.cnt[chide]++;
        if(d.st==dchase||d.st==dattack){d.st=dinvest;cout<<"The "<<d.name<<" loses sight of you.\n";}
        if(aware&&d.carn) p.addxp(4);
        cout<<"You hide.\n";
    }
    else{noise+=15;cout<<"You cannot find a good place. You make some noise.\n";}
}

void Encounter::dorun()
{
    if(p.sta<=0){cout<<"You are too tired to run. You stumble away.\n";d.dist+=1;return;}
    p.sta-=12;
    if(p.sta<0) p.sta=0;
    int s=psp();
    hid=0;
    if(d.st==dchase||d.st==dattack)
    {
        d.dist+=s+rnd(-2,2);
        cout<<"You run as fast as you can!\n";
    }
    else
    {
        d.dist+=s+4;
        noise+=30;
        cout<<"You run away. It is loud.\n";
    }
}

bool Encounter::throwfood(int i)
{
    Item it=p.inv.v[i];
    bool meat=it.id==iraw||it.id==icooked||it.id==ijerky;
    int c;
    if(d.carn) c=meat?65:(it.id==icanned?15:8);
    else c=it.id==iberries?70:(meat?3:12);
    if(d.id==trex) c-=20;
    if(d.id==compy) c+=15;
    p.inv.remove(i);
    cout<<"You throw the "<<it.name<<" away from you.\n";
    if(rnd(1,100)<=c)
    {
        d.st=dfeed;lured=2+rnd(0,1);d.dist+=10;noise=0;lureduse=1;
        cout<<"The "<<d.name<<" goes to the food.\n";
    }
    else cout<<"The "<<d.name<<" does not care.\n";
    return 1;
}

bool Encounter::itemmenu()
{
    int c=0;
    cout<<"\n";
    rep(i,p.inv.size())
    {
        Item &it=p.inv.v[i];
        if(it.type==tmed||it.type==tfood)
        {
            cout<<padl(num(i+1),2)<<". "<<pad(it.name+" x"+num(it.q),24)<<(it.type==tmed?"Use":"Throw")<<"\n";
            c++;
        }
    }
    if(c==0){cout<<"You have nothing to use.\n";return 0;}
    cout<<" 0. Back\n";
    int k=ask(0,p.inv.size());
    if(k==0) return 0;
    Item it=p.inv.v[k-1];
    if(it.type==tmed)
    {
        int b=p.hp,bl=p.bleed,lg=p.leg,sk=p.sick;
        p.treat(k-1);
        if(p.hp==b&&p.bleed==bl&&p.leg==lg&&p.sick==sk) return 0;
        noise+=5;
        return 1;
    }
    if(it.type==tfood) return throwfood(k-1);
    cout<<"You cannot use that now.\n";
    return 0;
}

bool Encounter::toolmenu()
{
    cout<<"\n1. Throw a rock away from you\n2. Use the Flashlight\n3. Make a fire (Wood and Matches)\n0. Back\n";
    int c=ask(0,3);
    if(c==0) return 0;
    if(c==1)
    {
        int ch=50+(d.hear>=8?10:0);
        if(d.st==dchase||d.st==dattack) ch-=40;
        cout<<"You throw a rock. It lands far away.\n";
        if(rnd(1,100)<=ch&&d.st!=ddefend)
        {
            d.st=dwander;d.dist+=12;noise=0;
            cout<<"The "<<d.name<<" turns toward the sound and walks away from you.\n";
        }
        else{noise+=10;cout<<"The "<<d.name<<" does not care.\n";}
        return 1;
    }
    if(c==2)
    {
        if(!p.has(iflash)){cout<<"You do not have a Flashlight.\n";return 0;}
        int ch=d.carn?(d.size<=2?45:15):10;
        if(p.tm>=1200||p.tm<330) ch+=20;
        cout<<"You shine the light at the "<<d.name<<".\n";
        if(rnd(1,100)<=ch)
        {
            if(d.carn){d.st=dflee;cout<<"The light scares it. It runs away.\n";}
            else{d.st=dalert;cout<<"It steps back and watches.\n";}
        }
        else{noise+=10;cout<<"The light does not help.\n";}
        return 1;
    }
    if(p.inv.cnt(iwood)<1||p.inv.cnt(imatches)<1){cout<<"You need Wood and Matches.\n";return 0;}
    p.pay(iwood,1);p.pay(imatches,1);
    int ch=d.carn?(d.size==1?75:(d.size==2?60:25)):20;
    cout<<"You light a fire.\n";
    if(rnd(1,100)<=ch)
    {
        if(d.carn){d.st=dflee;cout<<"The fire scares the "<<d.name<<". It runs away.\n";}
        else{d.st=dalert;cout<<"The "<<d.name<<" steps back.\n";}
    }
    else{noise+=10;cout<<"The fire does not scare it.\n";}
    return 1;
}

void Encounter::fight()
{
    int dm=p.wep.id>=0&&p.wep.dmg>0?p.wep.dmg:2;
    bool rng=p.wep.id==ibow;
    int need=rng?25:4;
    p.sta-=6;
    if(p.sta<0) p.sta=0;
    noise+=30;hid=0;
    if(d.dist>need)
    {
        if(rng) cout<<"The "<<d.name<<" is too far for an arrow.\n";
        else{cout<<"You walk closer.\n";d.dist-=6;if(d.dist<1) d.dist=1;}
        return;
    }
    int hc=rng?65:75;
    if(d.spd>=15) hc-=25;
    else if(d.spd>=12) hc-=10;
    if(d.size==4) hc+=10;
    if(p.sta<20) hc-=15;
    bool sneak=d.st==dwander||d.st==dfeed||d.st==drest;
    if(sneak) hc+=10;
    if(hc<10) hc=10;
    if(rnd(1,100)<=hc)
    {
        int x=dm*rnd(80,120)/100-d.def/2;
        if(sneak) x*=2;
        if(x<1) x=1;
        d.hp-=x;
        cout<<"You hit the "<<d.name<<" for "<<x<<(sneak?" (surprise hit).\n":".\n");
        if(d.hp<=0) return;
    }
    else cout<<"You miss.\n";
    aware=1;
    if(d.st!=dchase&&d.st!=dattack&&d.st!=ddefend)
    {
        if(d.id==gally) d.st=dflee;
        else if(d.carn)
        {
            if(d.dist<=14){d.st=dchase;chased=1;}
            else d.st=dinvest;
        }
        else d.st=d.size>=3?ddefend:dflee;
        cout<<"The "<<d.name<<" turns on you!\n";
    }
    if(d.carn&&d.hp*100<d.mxhp*30&&chance(60)){d.st=dflee;cout<<"The "<<d.name<<" is hurt. It runs away.\n";}
}

int Encounter::check()
{
    if(p.hp<=0) return 1;
    if(d.hp<=0) return 3;
    if(d.st==dflee&&d.dist>=25) return 0;
    if(d.dist>=45) return chased?2:0;
    if(d.dist>=40&&d.st!=dchase&&d.st!=dattack&&d.st!=ddefend) return chased?2:0;
    return -1;
}

int Encounter::run()
{
    if(!p.seen[d.id]){p.seen[d.id]=1;p.addxp(8);cout<<"\nNew animal seen: "<<d.name<<" (+8 XP)\n";}
    cout<<"\nA "<<d.name<<" is near.\n";
    int res=-1;
    while(1)
    {
        show();
        int c=ask(1,7),used=1;
        if(c==1) watch();
        else if(c==2) moveaway();
        else if(c==3) dohide();
        else if(c==4) dorun();
        else if(c==5) used=itemmenu();
        else if(c==6) used=toolmenu();
        else fight();
        if(!used) continue;
        res=check();
        if(res==1||res==3) break;
        react();
        p.adv(1);
        turn++;
        res=check();
        if(res>=0) break;
    }
    if(res==1) return 1;
    if(res==3)
    {
        cout<<"The "<<d.name<<" falls.\n";
        if(d.id==gally) p.give(iraw,3,0);
        else if(d.id==compy) p.give(iraw,1,0);
        else cout<<"It is too big. You cannot carry the meat.\n";
        p.addxp(10);
    }
    if(res==2){cout<<"You got away.\n";p.cnt[cescape]++;p.addxp(12);}
    if(res==0) cout<<"The "<<d.name<<" is far away now.\n";
    if(called&&(res==0||res==2)&&chance(35))
    {
        Dino e=wild(zone);
        rep(t,20) if(!e.carn) e=wild(zone);
        if(!e.carn) e=Dino(compy);
        e.st=dinvest;e.dist=rnd(25,35);
        cout<<"\nA loud call echoes. Something answers...\n";
        Encounter e2(p,e,zone);
        return e2.run();
    }
    return res;
}
