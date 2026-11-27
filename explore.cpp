#include "explore.h"
#include "site.h"
#include "util.h"

Room mk(int t,int a,int b,int c,int d,string x)
{
    Room r;
    r.type=t;r.a=a;r.b=b;r.c=c;r.d=d;r.txt=x;
    return r;
}

Fac getfac(int f)
{
    Fac z;
    z.n=0;
    if(f==fbuild)
    {
        z.name="Abandoned Research Building";
        z.intro="The building is dark and quiet. The front door was torn open.";
        z.outro="You leave the building by the back door.";
        z.r[z.n++]=mk(rclue,ksec1,icloth,2,0,"You enter the lobby. Papers cover the floor. A report lies on the desk.");
        z.r[z.n++]=mk(rdino,compy,dfeed,12,0,"Small animals are eating scraps in the hall.");
        z.r[z.n++]=mk(rclue,knote1,inotes,1,0,"The lab is a mess. A notebook is open on a table.");
        z.r[z.n++]=mk(rloot,isample,1,-1,0,"A cold box in the corner holds a Sample Case. You take it.");
        z.r[z.n++]=mk(rsurv,xemily,0,0,0,"You open the office door. Something moves under the desk.");
        z.r[z.n++]=mk(rfinal,ikey,1,fkeyd,0,"A back door leads outside. A drawer in the office desk holds a Security Key.");
    }
    else if(f==fstore)
    {
        z.name="Underground Storage Room";
        z.intro="Steel stairs go down into the dark.";
        z.outro="You climb the stairs back up into the light.";
        z.r[z.n++]=mk(rdoor,iflash,0,0,0,"The stairs go down. It is too dark to see.");
        z.r[z.n++]=mk(rloot,ikit,1,ibandage,2,"Medical shelves line the wall. You find supplies.");
        z.r[z.n++]=mk(rdino,compy,dwander,8,0,"Something moves behind the boxes.");
        z.r[z.n++]=mk(rloot,iparts,1,imetal,1,"A parts shelf stands in the corner. You find Radio Parts and Metal Parts.");
        z.r[z.n++]=mk(rclue,kmaint2,-1,0,0,"A maintenance record hangs on the wall.");
        z.r[z.n++]=mk(rfinal,ivest,1,-1,0,"A worker locker holds a Safety Vest.");
    }
    else if(f==ftunnel)
    {
        z.name="Old Maintenance Tunnel";
        z.intro="A narrow tunnel goes under the camp. Water drips from the roof.";
        z.outro="You leave the tunnel and breathe fresh air.";
        z.r[z.n++]=mk(rdoor,iflash,0,0,0,"The tunnel is pitch black.");
        z.r[z.n++]=mk(rloot,imetal,1,imatches,1,"A tool shelf by the entrance still has a few useful things.");
        z.r[z.n++]=mk(rclue,kmaint1,-1,0,0,"A repair sign is on the wall.");
        z.r[z.n++]=mk(rloot,ifuel,2,-1,0,"The pump room smells of oil. Two Fuel cans stand by the old pump.");
        z.r[z.n++]=mk(rdino,raptor,drest,14,0,"You hear slow breathing. A Velociraptor is sleeping ahead.");
        z.r[z.n++]=mk(rfinal,ibandage,1,-1,0,"The tunnel ends at a grate. A Bandage lies on the floor.");
    }
    else
    {
        z.name="Damaged Security Facility";
        z.intro="The guard post is wrecked. The lights are out.";
        z.outro="A back door opens to the gate yard.";
        z.r[z.n++]=mk(rtext,0,0,0,0,"The guard post door hangs open. Glass is on the floor.");
        z.r[z.n++]=mk(rsurv,xmark,0,0,0,"You hear someone breathing in a closet.");
        z.r[z.n++]=mk(rclue,ksec2,imetal,1,0,"The control room is dark. A report is taped to a screen.");
        z.r[z.n++]=mk(rdino,raptor,dfeed,10,0,"A Velociraptor is eating in the hall.");
        z.r[z.n++]=mk(rloot,ifuel,1,imatches,1,"A locker holds a Fuel can and Matches.");
        z.r[z.n++]=mk(rfinal,-1,0,-1,0,"The last room is empty and quiet.");
    }
    return z;
}

int wildmeet(Player &p,int zone)
{
    Encounter e(p,wild(zone),zone);
    return e.run()==1;
}

int room(Player &p)
{
    Fac f=getfac(p.dg);
    int r=p.prog[p.dg];
    if(r>=f.n) r=f.n-1;
    Room &x=f.r[r];
    cout<<"\n"<<f.name<<" - Room "<<r+1<<" of "<<f.n<<"\n";
    if(r==0) cout<<f.intro<<"\n";
    cout<<x.txt<<"\n";
    p.adv(15);
    int go=1;
    if(x.type==rloot)
    {
        if(x.a>=0) p.give(x.a,x.b,x.a==iparts?2:1);
        if(x.c>=0) p.give(x.c,x.d,x.c==iparts?2:1);
    }
    else if(x.type==rclue)
    {
        bool fresh=!p.clue[x.a];
        p.newclue(x.a);
        if(fresh&&x.b>=0) p.give(x.b,x.c,2);
    }
    else if(x.type==rdoor)
    {
        if(!p.has(x.a)){cout<<"You need a "<<Item(x.a).name<<" to go on.\n";go=0;}
        else cout<<"You use your "<<Item(x.a).name<<". You go on.\n";
    }
    else if(x.type==rdino)
    {
        Dino d(x.a);
        d.st=x.b;d.dist=x.c;
        Encounter e(p,d,zfac);
        int res=e.run();
        if(res==1) return 1;
        if(res==2){cout<<"You run out of the building.\n";p.dg=-1;return 0;}
    }
    else if(x.type==rsurv) meet(p,x.a);
    else if(x.type==rfinal)
    {
        if(x.a>=0&&(x.c<0||!p.fl[x.c])&&!p.has(x.a))
        {
            if(x.c>=0) p.fl[x.c]=1;
            p.give(x.a,x.b,2);
        }
        cout<<f.outro<<"\n";
        p.fdone[p.dg]=1;
        p.dg=-1;
        return p.hp<=0;
    }
    if(go) p.prog[p.dg]++;
    return p.hp<=0;
}

void evtracks(Player &p,int zone)
{
    Dino d=wild(zone);
    cout<<"\nYou find fresh tracks. They look like tracks of a "<<d.name<<".\n";
    p.cnt[ctrack]++;
    if(p.cnt[ctrack]<=3) p.addxp(5);
    if(p.inparty(xsarah)) cout<<"Sarah: \"They are fresh. The animal passed here less than an hour ago.\"\n";
    cout<<"You stay careful and look around.\n";
    p.adv(10);
}

void evsupply(Player &p)
{
    int a[8]={icanned,iwater,ibandage,icloth,imatches,irope,ijerky,ipills};
    cout<<"\nYou find a supply box by the path.\n";
    p.give(a[rnd(0,7)],1,0);
    if(chance(50)) p.give(a[rnd(0,7)],1,0);
    p.adv(10);
}

void evcamp(Player &p)
{
    int a[5]={icanned,imatches,icloth,iberries,irope};
    cout<<"\nYou find an abandoned campsite. A few things were left behind.\n";
    p.give(a[rnd(0,4)],1,0);
    p.give(a[rnd(0,4)],1,0);
    p.adv(15);
}

void evfence(Player &p)
{
    cout<<"\nYou find a broken fence. It was pushed out from the inside.\n";
    p.newclue(kmemo);
    p.adv(10);
}

void evblock(Player &p)
{
    cout<<"\nA big tree fell across the path.\n1. Chop it with an Axe\n2. Go around it\n";
    int c=ask(1,2);
    if(c==1&&p.has(iaxe))
    {
        cout<<"You chop the tree. It takes some time. You keep some wood.\n";
        p.adv(25);p.sta-=8;
        if(p.sta<0) p.sta=0;
        p.give(iwood,1,0);
        return;
    }
    if(c==1) cout<<"You do not have an Axe.\n";
    cout<<"You walk around the tree. It costs time and stamina.\n";
    p.adv(20);p.sta-=6;
    if(p.sta<0) p.sta=0;
}

void evwater(Player &p)
{
    cout<<"\nYou find a clear spring. The water looks clean.\n";
    p.thirst-=40;
    if(p.thirst<0) p.thirst=0;
    cout<<"You drink. Thirst -40.\n";
    if(p.has(ibottle)){cout<<"You fill your bottle.\n";p.give(iwater,2,0);}
    p.ondo(adrink);
    p.adv(15);
}

void evworker(Player &p)
{
    cout<<"\nYou find a worker lying by the path. He is hurt and scared.\n";
    cout<<"1. Use a Bandage\n2. Give Clean Water\n3. Leave him\n";
    int c=ask(1,3);
    if(c==3){cout<<"You leave him. You feel bad about it.\n";return;}
    int it=c==1?ibandage:iwater;
    if(!p.pay(it,1)){cout<<"You do not have a "<<Item(it).name<<".\n";return;}
    p.fl[fworker]=1;
    p.helped();
    cout<<"He thanks you. \"The old camp is east of the river. Please stay safe.\"\n";
    cout<<"He gives you some Metal Parts.\n";
    p.give(imetal,1,0);
    p.adv(15);
}

void evradio(Player &p)
{
    cout<<"\nYou find a broken radio in the grass.\n";
    if(!p.fl[fparts]){p.fl[fparts]=1;cout<<"You take its Radio Parts.\n";p.give(iparts,1,2);}
    else cout<<"It is only junk.\n";
    p.adv(10);
}

int event(Player &p,int zone)
{
    int r=rnd(1,100);
    if(r<=45)
    {
        cout<<"\nSomething moves nearby...\n";
        return wildmeet(p,zone);
    }
    if(r<=56) evtracks(p,zone);
    else if(r<=62){cout<<"\nYou hear a loud animal call far away. You stop and stay quiet for a while.\n";p.adv(10);}
    else if(r<=70) evsupply(p);
    else if(r<=75) evcamp(p);
    else if(r<=80) evfence(p);
    else if(r<=86) evblock(p);
    else if(r<=90&&(zone==zforest||zone==zriver)) evwater(p);
    else if(r<=93&&!p.fl[fworker]) evworker(p);
    else if(r<=96&&!p.fl[fparts]) evradio(p);
    else cout<<"\nYou walk on. Nothing happens.\n";
    return p.hp<=0;
}

int searcharea(Player &p,int zone)
{
    p.adv(30);
    int r=rnd(1,100);
    if(zone==zforest)
    {
        p.cnt[cforest]++;
        if(p.cnt[cforest]==2&&p.svs[xjack]==vmiss){meet(p,xjack);return 0;}
        if(r<=30)
        {
            int n=p.has(iaxe)?2:1;
            cout<<"\nYou cut some wood.\n";
            p.give(iwood,n,0);
        }
        else if(r<=55){cout<<"\nYou find a bush with berries.\n";p.give(iberries,rnd(2,3),0);}
        else if(r<=70) evtracks(p,zone);
        else if(r<=80) evcamp(p);
        else if(r<=90){cout<<"\nSomething moves between the trees...\n";return wildmeet(p,zone);}
        else cout<<"\nYou search the area. You find nothing useful.\n";
    }
    else if(zone==zriver)
    {
        p.cnt[criver]++;
        if(!p.fl[fbag]&&p.cnt[criver]>=2)
        {
            cout<<"\nYou see a team bag stuck in the reeds. You pull it out.\n";
            p.fl[fbag]=1;
            p.give(ivest,1,1);p.give(ipills,1,1);p.give(icanned,1,1);
            p.ondo(abag);
            return 0;
        }
        if(r<=30) evtracks(p,zone);
        else if(r<=65){cout<<"\nAnimals come to the river to drink...\n";return wildmeet(p,zone);}
        else cout<<"\nYou search the river bank. You find nothing useful.\n";
    }
    else if(zone==zroad)
    {
        if(r<=20) evsupply(p);
        else if(r<=45) evtracks(p,zone);
        else if(r<=70){cout<<"\nYou hear heavy steps near the road...\n";return wildmeet(p,zone);}
        else cout<<"\nYou search the old road. You find nothing useful.\n";
    }
    else
    {
        if(r<=15){cout<<"\nYou find a lost pack on the trail.\n";p.give(icanned,1,0);p.give(icloth,1,0);}
        else if(r<=40) evtracks(p,zone);
        else if(r<=65){cout<<"\nYou hear scratching on the rocks...\n";return wildmeet(p,zone);}
        else cout<<"\nThe trail has little to offer. You find nothing useful.\n";
    }
    return p.hp<=0;
}

int rest(Player &p,int zone,int site)
{
    cout<<"\n";
    title("REST");
    cout<<"Stamina: "<<p.sta<<"/"<<p.stamax()<<"   Hunger: "<<p.hunger<<"   Thirst: "<<p.thirst<<"\n\n";
    cout<<"1. Rest for 1 hour\n2. Sleep for 8 hours\n0. Back\n";
    int c=ask(0,2);
    if(c==0) return 0;
    int hours=c==1?1:8;
    int risk;
    if(site>=0)
    {
        int s[nsite]={4,3,5,p.fl[frex]==1?12:5,7,3};
        risk=s[site];
    }
    else risk=zone==zriver?9:(zone==zroad?6:7);
    if(p.dg>=0) risk=10;
    if(p.tm>=1200||p.tm<330) risk+=3;
    int bonus=0;
    if(hours==8)
    {
        if(site==scamp&&p.fl[fcamp]){risk=0;cout<<"The camp fence keeps animals out.\n";}
        else if(p.has(itent)){risk=risk*3/10;bonus=8;cout<<"You put up your tent.\n";}
        else if(p.inv.cnt(ishelter)>0){p.pay(ishelter,1);risk=risk*4/10;bonus=5;cout<<"You build your shelter.\n";}
        else if(p.inv.cnt(ifire)>0){p.pay(ifire,1);risk=risk/2;bonus=5;cout<<"You light your campfire.\n";}
    }
    cout<<"You rest.\n";
    rep(h,hours)
    {
        p.adv(60);
        p.rested(60,bonus);
        if(hours==8&&p.hunger<70&&p.thirst<70&&!p.bleed) p.heal(3);
        if(p.hp<=0) return 1;
        if(rnd(1,100)<=risk)
        {
            Dino d=wild(p.dg>=0?zfac:zone);
            if(site==sres&&p.fl[frex]==1&&chance(40)) d=Dino(trex);
            rep(t,20) if(!d.carn) d=wild(p.dg>=0?zfac:zone);
            if(!d.carn) d=Dino(compy);
            d.st=dinvest;d.dist=rnd(15,25);
            cout<<"\nYou wake up. Something is near!\n";
            Encounter e(p,d,p.dg>=0?zfac:zone);
            return e.run()==1;
        }
    }
    cout<<"\nYou feel better. Stamina: "<<p.sta<<"/"<<p.stamax()<<"\n";
    return 0;
}

int rivermenu(Player &p)
{
    for(;;)
    {
        cout<<"\n";
        title("RIVER");
        cout<<"Thirst: "<<p.thirst<<"/100\n\n";
        cout<<"1. Drink water\n2. Fill your bottle\n3. Search the area\n0. Back\n";
        int c=ask(0,3);
        if(c==0) return 0;
        if(c==1)
        {
            if(p.thirst<10){cout<<"You are not thirsty.\n";continue;}
            p.thirst-=40;
            if(p.thirst<0) p.thirst=0;
            cout<<"The water is cold and clear. Thirst -40.\n";
            p.adv(10);
            p.ondo(adrink);
        }
        else if(c==2)
        {
            if(!p.has(ibottle)){cout<<"You do not have a Water Bottle.\n";continue;}
            int n=0;
            rep(k,3) if(p.weight()+1<=p.cap()){p.give(iwater,1,0);n++;}
            if(n==0) cout<<"You cannot carry more water.\n";
            else{cout<<"You fill your bottle.\n";p.ondo(adrink);}
            p.adv(10);
        }
        else return searcharea(p,zriver);
        if(p.hp<=0) return 1;
    }
}
