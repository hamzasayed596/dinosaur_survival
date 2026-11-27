#include "site.h"
#include "explore.h"
#include "shop.h"
#include "util.h"

enum{acserch,acradio,acwatr,acforest,acrest,acshed,acfence,actunnel,actrade,acunder,acbuild,acgen,acsarah,acemily,aclook,acopen,acsec,acmark,acsend,acboat,actake,acidle};

int sitezone(int sid){return sid==scrash||sid==scamp||sid==sstore?zforest:(sid==sradio?zmount:zroad);}

void fates(Player &p)
{
    cout<<"\nWhat happened to the others:\n";
    rep(k,nsv)
    {
        string s;
        if(p.svs[k]==vsafe||p.svs[k]==valive) s="Safe with you.";
        else if(p.svs[k]==vinj) s="Still on the island, waiting for help.";
        else if(p.svs[k]==vmiss) s="Missing. Nobody found this person.";
        else s="Did not survive.";
        cout<<"  "<<pad(svname(k),18)<<s<<"\n";
    }
    cout<<"\nDays on the island: "<<p.day<<"\n";
}

void ending(Player &p,int kind)
{
    p.fl[fend]=kind;
    cout<<"\n";
    title("ENDING "+num(kind)+": "+(kind==1?"RESCUE":(kind==2?"TEAM RESCUE":(kind==3?"LEFT BEHIND":"LOST SIGNAL"))));
    if(kind==1)
    {
        cout<<"The signal goes out. A voice answers:\n\"We hear you. Help is coming.\"\n";
        cout<<"The next morning a rescue helicopter lands at the station.\n";
        cout<<"You are going home. Not everyone is with you.\nThe rescue teams will search the island for the others.\n";
    }
    else if(kind==2)
    {
        cout<<"The signal goes out. A voice answers:\n\"We hear you. Help is coming.\"\n";
        cout<<"Your team waits with you at the station. Nobody is left behind.\n";
        cout<<"The next morning a rescue helicopter lands. All of you go home.\n";
        p.unlock(arescue);
    }
    else if(kind==3)
    {
        cout<<"You put Fuel in the boat and leave the dock.\nThe island gets smaller and smaller.\n";
        cout<<"You are safe, but you left people behind.\nYou will tell the rescue teams where to look. You hope it is not too late.\n";
    }
    else
    {
        cout<<"You wait at the radio station. The radio stays quiet.\nDays pass. Nobody knows where you are.\n";
        cout<<"You never called for help. Your story ends here.\n";
    }
    fates(p);
    if(p.has(isample)) cout<<"\nYou also carry the Sample Case. The research will not be lost.\n";
    cout<<"\nThank you for playing DINOSAUR SURVIVAL.\n";
}

int meet(Player &p,int k)
{
    string n=svname(k);
    cout<<"\n";
    if(p.svs[k]==vdead){cout<<"You find "<<n<<". It is too late. "<<n<<" did not survive.\n";return 0;}
    if(k==xjack)
    {
        cout<<"You hear a voice. \"Hey! Over here!\"\nIt is Jack Miller from your rescue team.\n";
        cout<<"Jack: \"I am so glad to see you. I hurt my ankle, but I can walk.\"\n";
        cout<<"He has the team bag. He shares some supplies.\n";
        p.svs[k]=valive;p.onfind(k);p.addxp(25);
        p.give(ibandage,2,0);p.give(icanned,1,0);p.give(iwater,1,0);
        cout<<"Jack: \"Stay quiet near big animals. I will come with you.\"\n";
    }
    else if(k==xsarah)
    {
        if(p.svs[k]==vmiss)
        {
            cout<<"You find Sarah Reed in a broken truck. She has a deep cut on her arm.\n";
            cout<<"Sarah: \"Please help me. I cannot wait more than a day.\"\n";
            p.svs[k]=vinj;p.svt[k]=p.clk();p.onfind(k);p.addxp(25);
        }
        else cout<<"Sarah Reed waits for help. Her arm is bleeding.\n";
        cout<<"\n1. Use a Bandage\n2. Use a First Aid Kit\n3. Leave her for now\n";
        int c=ask(1,3);
        if(c==3){cout<<"Sarah: \"Please come back soon.\"\n";return 0;}
        int it=c==1?ibandage:ikit;
        if(!p.pay(it,1)){cout<<"You do not have a "<<Item(it).name<<".\n";return 0;}
        p.svs[k]=valive;p.helped();
        cout<<"You treat her arm.\nSarah: \"Thank you. I can walk now. I will come with you.\"\n";
        bool fresh=!p.clue[knote2];
        p.newclue(knote2);
        if(fresh) p.give(inotes,1,2);
    }
    else if(k==xalex)
    {
        cout<<"The door opens. Alex Carter was stuck behind a fallen shelf.\n";
        cout<<"Alex: \"Thank you! I can fix the generator and the radio. I need Fuel, Metal Parts and Radio Parts.\"\n";
        p.svs[k]=valive;p.onfind(k);p.addxp(25);
    }
    else if(k==xemily)
    {
        if(p.svs[k]==vmiss)
        {
            cout<<"You open the office door. Dr. Emily Brooks hides under the desk. She is weak and thirsty.\n";
            cout<<"Emily: \"Water... please. I have had none for a day.\"\n";
            p.svs[k]=vinj;p.svt[k]=p.clk();p.onfind(k);p.addxp(25);
        }
        else cout<<"Dr. Emily Brooks is still under the desk. She is very weak.\n";
        cout<<"\n1. Give Clean Water\n2. Give food\n3. Leave her for now\n";
        int c=ask(1,3);
        if(c==3){cout<<"Emily: \"Please come back with water.\"\n";return 0;}
        if(c==2)
        {
            cout<<"Emily: \"Thank you, but I need water most.\"\n";
            return 0;
        }
        if(!p.pay(iwater,1)){cout<<"You do not have Clean Water.\n";return 0;}
        p.svs[k]=valive;p.helped();
        cout<<"She drinks slowly.\nEmily: \"Thank you. I will come with you. Take this key. It opens the secure doors.\"\n";
        if(!p.fl[fkeyd]&&!p.has(ikey)){p.fl[fkeyd]=1;p.give(ikey,1,2);}
        p.newclue(kletter);
    }
    else
    {
        if(p.svs[k]==vmiss)
        {
            cout<<"You open the closet. Mark Wilson sits in the dark. He is shaking.\n";
            cout<<"Mark: \"Are they gone? Please do not leave me here.\"\n";
            p.svs[k]=vinj;p.svt[k]=0;p.onfind(k);p.addxp(25);
        }
        else cout<<"Mark Wilson is still in the closet. He looks afraid.\n";
        cout<<"\n1. Promise to take him to the radio station\n2. Leave him for now\n";
        if(ask(1,2)==2){cout<<"Mark stays in the closet.\n";return 0;}
        p.svs[k]=valive;p.fl[fcode]=1;p.addxp(10);
        cout<<"Mark: \"Thank you. The gate code is 4-1-7. The gate also needs power and a repair. I will come with you.\"\n";
    }
    return 0;
}

int rexcheck(Player &p)
{
    if(p.fl[frex]!=1||!chance(6)) return 0;
    cout<<"\nThe ground shakes. You hear heavy steps. The Tyrannosaurus rex is coming back!\n";
    Dino d(trex);
    d.st=dinvest;d.dist=30;
    Encounter e(p,d,zroad);
    int r=e.run();
    if(r==1) return 1;
    p.fl[frex]=2;
    if(e.lureduse&&r==0) cout<<"The Tyrannosaurus rex leaves with the food. It does not come back.\n";
    else cout<<"The Tyrannosaurus rex walks off into the forest.\n";
    return 0;
}

int arrive(Player &p,int sid)
{
    bool first=p.fl[fdsc+sid]!=2;
    p.fl[fdsc+sid]=2;
    p.onvisit(sid);
    if(first&&sid!=scrash){cout<<"\nYou arrive at the "<<sitename(sid)<<".\n";p.addxp(10);}
    if(sid==sradio)
    {
        int c=0;
        rep(k,nsv) if(p.svs[k]==valive){p.svs[k]=vsafe;c++;}
        if(c) cout<<"The people with you are safe at the station.\n";
    }
    if(!first) return 0;
    if(sid==sres)
    {
        cout<<"\nYou stop. A Tyrannosaurus rex is resting by the research building. It has not seen you.\n";
        Dino d(trex);
        d.st=drest;d.dist=40;
        Encounter e(p,d,zroad);
        int r=e.run();
        if(r==1) return 1;
        p.fl[frex]=1;
        if(e.lureduse&&r==0){p.fl[frex]=2;cout<<"The Tyrannosaurus rex leaves with the food. The yard is quiet now.\n";}
    }
    else if(sid==sgate)
    {
        cout<<"\nA herd of Triceratops is eating on the road near the gate.\n";
        Dino d(trike);
        d.st=dfeed;d.dist=22;
        Encounter e(p,d,zroad);
        if(e.run()==1) return 1;
    }
    else if(sid==sstore)
    {
        cout<<"\nSmall animals are eating near the sheds.\n";
        Dino d(compy);
        d.st=dfeed;d.dist=14;
        Encounter e(p,d,zforest);
        if(e.run()==1) return 1;
    }
    return p.hp<=0;
}

string sitetext(Player &p,int sid)
{
    string s;
    if(sid==scrash)
    {
        if(!p.fl[fcrash]) s="Your helicopter crashed during the storm.\n\nYour radio is damaged.\nYou need water and medical supplies.\n\nA sound comes from the forest.";
        else s="The helicopter lies broken on the beach. The forest is to the east.";
        if(p.has(iradio)) s+="\nYou have a working radio.";
    }
    else if(sid==scamp)
    {
        s="An old maintenance camp. Boxes and tools lie around. A shed stands at the back.";
        if(p.svs[xalex]==vmiss) s+="\nYou hear knocking from the shed.";
        if(p.fl[fcamp]) s+="\nThe fence keeps animals out.";
    }
    else if(sid==sstore) s="Metal sheds stand in a row. A steel door leads down into the ground.";
    else if(sid==sres)
    {
        s="A big research compound. Fences are broken and tracks are everywhere.";
        if(p.fl[frex]==1) s+="\nThe Tyrannosaurus rex is still close.";
        else if(p.fl[frex]==2) s+="\nIt is quiet now.";
        if(p.fl[fpower]) s+="\nThe generator is running.";
    }
    else if(sid==sgate)
    {
        s="A tall steel gate blocks the road. A guard post stands next to it.";
        s+=p.fl[fgate]?"\nThe gate is open.":"\nThe gate is closed.";
    }
    else
    {
        s="A small radio station with a tall antenna. A boat is tied to the dock.";
        if(p.fl[fpower]) s+="\nThe station has power.";
        else s+="\nThe station has no power.";
    }
    return s;
}

void opt(vector<string> &o,vector<int> &a,string s,int id)
{
    pb(o,s);
    pb(a,id);
}

int choose(vector<string> &o)
{
    int n=sz(o);
    cout<<"\n";
    rep(i,n) cout<<i+1<<". "<<o[i]<<"\n";
    cout<<n+1<<". Inventory\n"<<n+2<<". View Map\n"<<n+3<<". Save Game\n0. Back\n";
    return ask(0,n+3);
}

void search(Player &p,int sid)
{
    int c=p.cnt[csrch+sid]++;
    p.adv(30);
    if(sid==scrash)
    {
        if(c==0)
        {
            cout<<"\nYou search the helicopter. You find an emergency kit.\n";
            p.give(ipack,1,1);
            int k=p.inv.find(ipack);
            if(k>=0) p.equip(k);
            p.give(iflash,1,1);p.give(ibottle,1,1);p.give(icanned,2,1);p.give(ibandage,2,1);
            p.fl[fcrash]=1;
            p.newclue(kmsg1);
        }
        else if(c==1)
        {
            cout<<"\nYou search the cargo area.\n";
            p.give(icloth,2,1);p.give(imatches,1,1);p.give(irope,1,1);p.give(imetal,1,1);p.give(ipills,1,1);
        }
        else cout<<"\nThere is nothing more to find.\n";
    }
    else if(sid==scamp)
    {
        if(c==0)
        {
            cout<<"\nYou search the old boxes.\n";
            p.give(icanned,2,1);p.give(imatches,1,1);p.give(icloth,1,1);
            p.newclue(kmap);
        }
        else if(c==1)
        {
            cout<<"\nYou search the work benches.\n";
            p.give(ifuel,1,1);p.give(imetal,1,1);p.give(icompass,1,1);p.give(ibandage,1,1);
        }
        else cout<<"\nThere is nothing more to find.\n";
    }
    else if(sid==sstore)
    {
        if(c==0)
        {
            cout<<"\nYou search the metal sheds.\n";
            p.give(icloth,2,1);p.give(iwood,1,1);p.give(iaxe,1,1);
        }
        else if(c==1)
        {
            cout<<"\nYou search the back shed.\n";
            p.give(ifuel,1,1);p.give(icanned,1,1);p.give(iwater,1,1);
        }
        else cout<<"\nThere is nothing more to find.\n";
    }
    else
    {
        if(c==0)
        {
            cout<<"\nOld trucks stand in the yard. You search them.\n";
            p.give(ifuel,1,1);p.give(icloth,1,1);
        }
        else if(c==1&&p.svs[xsarah]==vmiss) meet(p,xsarah);
        else if(c<=2&&!p.clue[knote3])
        {
            cout<<"\nYou find a notebook in a truck.\n";
            p.newclue(knote3);
            p.give(inotes,1,2);
        }
        else cout<<"\nThere is nothing more to find.\n";
    }
}

void generator(Player &p)
{
    if(p.fl[fpower]){cout<<"\nThe generator is running. The island has power.\n";return;}
    cout<<"\nA big generator stands in a shed. It is off.\n";
    if(!p.fl[fgen]){p.fl[fgen]=1;p.newclue(kmemo);p.addxp(5);}
    cout<<"It needs 2 Fuel";
    if(!p.inparty(xalex)) cout<<" and 1 Metal Parts for the old pump";
    cout<<".\nYou have: Fuel "<<p.inv.cnt(ifuel)<<", Metal Parts "<<p.inv.cnt(imetal)<<".\n";
    bool ok=p.inv.cnt(ifuel)>=2&&(p.inparty(xalex)||p.inv.cnt(imetal)>=1);
    if(!ok) return;
    cout<<"\n1. Start the generator\n2. Not now\n";
    if(ask(1,2)==2) return;
    p.pay(ifuel,2);
    if(!p.inparty(xalex)) p.pay(imetal,1);
    else cout<<"Alex fixes the pump for you.\n";
    p.adv(45);
    p.fl[fpower]=1;
    p.ondo(apower);
    p.addxp(40);
    cout<<"The generator coughs, then roars. Lights come on across the island.\n";
}

void gatelook(Player &p)
{
    if(p.fl[fgate]){cout<<"\nThe gate is open.\n";return;}
    cout<<"\nThe gate is closed.\n";
    cout<<"Power: "<<(p.fl[fpower]?"ON":"OFF")<<"\n";
    cout<<"Key or code: "<<(p.has(ikey)||p.fl[fcode]?"You have it":"You do not have it")<<"\n";
    cout<<"Motor repair: "<<(p.inparty(xalex)?"Alex can do it":(p.inv.cnt(imetal)>=1?"You have Metal Parts":"You need Metal Parts"))<<"\n";
}

void gateopen(Player &p)
{
    if(p.fl[fgate]){cout<<"\nThe gate is already open.\n";return;}
    if(!p.fl[fpower]){cout<<"\nThe gate has no power. Start the generator at the Research Center.\n";return;}
    if(!p.has(ikey)&&!p.fl[fcode]){cout<<"\nYou need the Security Key or the gate code.\n";return;}
    if(!p.inparty(xalex)&&p.inv.cnt(imetal)<1){cout<<"\nThe gate motor is damaged. You need Metal Parts, or Alex to fix it.\n";return;}
    if(!p.inparty(xalex)) p.pay(imetal,1);
    else cout<<"\nAlex fixes the gate motor.\n";
    p.adv(30);
    p.fl[fgate]=1;
    p.ondo(agate);
    p.addxp(40);
    cout<<"The gate opens with a loud noise. The road to the radio station is open.\n";
}

int sendsignal(Player &p)
{
    if(!p.fl[fpower]){cout<<"\nThe station has no power. Start the generator at the Research Center first.\n";return 0;}
    if(!p.has(iradio)){cout<<"\nYou need a working radio. Repair one with Radio Parts and Metal Parts.\n";return 0;}
    cout<<"\nYou connect your radio to the antenna. The island has power.\nYou call for help...\n";
    p.adv(30);
    p.fl[fsignal]=1;
    p.ondo(asignal);
    p.adv(150);
    int miss=0,safe=0;
    rep(k,nsv)
    {
        if(p.svs[k]==vsafe) safe++;
        else if(p.svs[k]==vmiss||p.svs[k]==vinj) miss++;
    }
    ending(p,miss==0&&safe>0?2:1);
    return 1;
}

int takeboat(Player &p)
{
    if(p.inv.cnt(ifuel)<3){cout<<"\nThe boat needs 3 Fuel. You have "<<p.inv.cnt(ifuel)<<".\n";return 0;}
    int miss=0,safe=0;
    rep(k,nsv)
    {
        if(p.svs[k]==vsafe) safe++;
        else if(p.svs[k]==vmiss||p.svs[k]==vinj) miss++;
    }
    cout<<"\nLeave the island now by boat?\n";
    if(miss>0) cout<<"Some people are still missing or waiting for help. They will be left behind.\n";
    cout<<"1. Yes, leave now\n2. No, stay\n";
    if(ask(1,2)==2) return 0;
    p.pay(ifuel,3);
    p.adv(120);
    ending(p,miss>0?3:(safe>0?2:1));
    return 1;
}

int waitfor(Player &p)
{
    if(p.fl[fpower]&&p.has(iradio)){cout<<"\nYour radio works and the station has power. Send the signal!\n";return 0;}
    cout<<"\nThe radio is not ready. If you wait here, nobody will hear you.\n";
    cout<<"1. Wait anyway (this ends the game)\n2. Go on working\n";
    if(ask(1,2)==2) return 0;
    p.adv(600);
    ending(p,4);
    return 1;
}

int sitemenu(Player &p,Map &m,int sid)
{
    p.scene(upper(sitename(sid)),sitename(sid),sitetext(p,sid));
    vector<string> o;
    vector<int> a;
    if(sid==scrash)
    {
        opt(o,a,"Search the helicopter",acserch);
        opt(o,a,"Check the radio",acradio);
        opt(o,a,"Look for water",acwatr);
        opt(o,a,"Enter the forest",acforest);
        opt(o,a,"Rest",acrest);
    }
    else if(sid==scamp)
    {
        opt(o,a,"Search the camp",acserch);
        if(p.svs[xalex]==vmiss) opt(o,a,"Open the shed door",acshed);
        if(!p.fl[fcamp]) opt(o,a,"Fix the camp fence",acfence);
        opt(o,a,"Enter the Old Maintenance Tunnel",actunnel);
        if(p.inparty(xjack)||p.inparty(xalex)) opt(o,a,"Trade supplies with the team",actrade);
        opt(o,a,"Rest",acrest);
    }
    else if(sid==sstore)
    {
        opt(o,a,"Search the sheds",acserch);
        opt(o,a,"Enter the Underground Storage Room",acunder);
        opt(o,a,"Rest",acrest);
    }
    else if(sid==sres)
    {
        opt(o,a,"Search the yard",acserch);
        opt(o,a,"Enter the Abandoned Research Building",acbuild);
        opt(o,a,"Check the generator",acgen);
        if(p.svs[xsarah]==vinj) opt(o,a,"Help Sarah",acsarah);
        if(p.svs[xemily]==vinj) opt(o,a,"Go back to Emily's office",acemily);
        opt(o,a,"Rest",acrest);
    }
    else if(sid==sgate)
    {
        opt(o,a,"Look at the gate",aclook);
        opt(o,a,"Open the gate",acopen);
        opt(o,a,"Enter the Damaged Security Facility",acsec);
        if(p.svs[xmark]==vinj) opt(o,a,"Check the closet",acmark);
        opt(o,a,"Rest",acrest);
    }
    else
    {
        opt(o,a,"Look at the radio room",aclook);
        opt(o,a,"Send a rescue signal",acsend);
        opt(o,a,"Look at the boat",acboat);
        opt(o,a,"Take the boat and leave",actake);
        opt(o,a,"Wait for help here",acidle);
        opt(o,a,"Rest",acrest);
    }
    int c=choose(o),n=sz(o);
    if(c==0) return gback;
    if(c==n+1) return ginv;
    if(c==n+2) return gmap;
    if(c==n+3) return gsave;
    int act=a[c-1];
    if(sid==sres&&act!=acrest&&rexcheck(p)) return gdie;
    if(p.hp<=0) return gdie;
    switch(act)
    {
    case acserch:search(p,sid);break;
    case acradio:
        if(p.has(iradio)){p.radiohint();break;}
        cout<<"\nThe helicopter radio is broken. It needs Radio Parts and Metal Parts.\n";
        cout<<"You have: Radio Parts "<<p.inv.cnt(iparts)<<", Metal Parts "<<p.inv.cnt(imetal)<<".\n";
        if(p.inv.cnt(iparts)>=1&&(p.inv.cnt(imetal)>=1||p.inparty(xalex)))
        {
            cout<<"You can fix it now.\n1. Repair the radio\n2. Not now\n";
            if(ask(1,2)==1) p.dorec(rradio);
        }
        break;
    case acwatr:
        if(!p.fl[fwatr]){p.fl[fwatr]=1;p.addxp(5);cout<<"\nYou listen. You hear running water to the east.\n";}
        else cout<<"\nThe river is east of here. Walk through the forest.\n";
        p.adv(10);
        break;
    case acforest:
        p.x=m.sx[sid]+1;
        p.steps++;p.sta-=2;
        if(p.sta<0) p.sta=0;
        p.adv(7);
        cout<<"\nYou walk into the forest.\n";
        return gback;
    case acrest:
        if(rest(p,sitezone(sid),sid)) return gdie;
        break;
    case acshed:
        if(!(p.has(iaxe)||p.has(irope))){cout<<"\nThe shed door is stuck. Someone is knocking inside! You need an Axe or a Rope.\n";break;}
        cout<<"\nYou use your "<<(p.has(iaxe)?"Axe":"Rope")<<" to open the door.\n";
        meet(p,xalex);
        break;
    case acfence:
        if(p.inv.cnt(iwood)<3||p.inv.cnt(irope)<1)
        {
            cout<<"\nTo fix the fence you need 3 Wood and 1 Rope. You have "<<p.inv.cnt(iwood)<<" Wood and "<<p.inv.cnt(irope)<<" Rope.\n";
            break;
        }
        p.pay(iwood,3);p.pay(irope,1);
        p.adv(60);
        p.fl[fcamp]=1;
        p.ondo(acamp);
        p.addxp(20);
        cout<<"\nYou fix the fence. Animals cannot enter the camp now. You can sleep safely here.\n";
        break;
    case actunnel:
        p.dg=ftunnel;
        cout<<"\n"<<getfac(ftunnel).intro<<"\n";
        return gback;
    case acunder:
        p.dg=fstore;
        cout<<"\n"<<getfac(fstore).intro<<"\n";
        return gback;
    case acbuild:
        p.dg=fbuild;
        cout<<"\n"<<getfac(fbuild).intro<<"\n";
        return gback;
    case acsec:
        p.dg=fsec;
        cout<<"\n"<<getfac(fsec).intro<<"\n";
        return gback;
    case actrade:
    {
        Shop s;
        s.setup();
        s.run(p,p.inparty(xalex)?"Alex":"Jack");
        break;
    }
    case acgen:generator(p);break;
    case acsarah:meet(p,xsarah);break;
    case acemily:meet(p,xemily);break;
    case acmark:meet(p,xmark);break;
    case aclook:
        if(sid==sgate) gatelook(p);
        else
        {
            cout<<"\nThe radio room is full of dusty machines. The antenna cable is still good.\n";
            cout<<"Power: "<<(p.fl[fpower]?"ON":"OFF")<<"   Your radio: "<<(p.has(iradio)?"Ready":"Not ready")<<"\n";
            p.newclue(kmsg2);
        }
        break;
    case acopen:gateopen(p);break;
    case acsend:if(sendsignal(p)) return gfin;break;
    case acboat:
        cout<<"\nThe boat is old but strong. It needs 3 Fuel to cross the sea. You have "<<p.inv.cnt(ifuel)<<" Fuel.\n";
        p.fl[fboat]=1;
        break;
    case actake:if(takeboat(p)) return gfin;break;
    case acidle:if(waitfor(p)) return gfin;break;
    }
    if(p.hp<=0) return gdie;
    return gstay;
}
