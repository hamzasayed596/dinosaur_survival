#include "item.h"
#include "util.h"

Item::Item(){
    id=-1;name="None";desc="";type=-1;
    wt=price=heal=eat=dr=dmg=prot=cap=fx=0;
    q=1;key=0;
}

Item::Item(int i){
    *this=Item();
    id=i;
    switch(i){
    case iknife:name="Knife";type=ttool;wt=1;price=15;desc="Cuts wood and rope.";break;
    case iaxe:name="Axe";type=tweapon;wt=3;price=30;dmg=10;desc="Chops wood. A weak weapon.";break;
    case irope:name="Rope";type=ttool;wt=2;price=12;desc="Strong rope.";break;
    case iflash:name="Flashlight";type=ttool;wt=1;price=25;desc="Light for dark places.";break;
    case icompass:name="Compass";type=ttool;wt=1;price=20;desc="Shows the way in the hills.";break;
    case imatches:name="Matches";type=ttool;wt=1;price=10;desc="Used to make fire.";break;
    case ibandage:name="Bandage";type=tmed;wt=1;price=10;heal=10;fx=1;break;
    case ikit:name="First Aid Kit";type=tmed;wt=2;price=40;heal=35;fx=3;break;
    case ipills:name="Painkillers";type=tmed;wt=1;price=15;heal=10;fx=4;break;
    case ipack:name="Backpack";type=tgear;wt=1;price=30;cap=15;desc="Carry more things.";break;
    case ibottle:name="Water Bottle";type=ttool;wt=1;price=10;desc="Fill it at the river.";break;
    case itent:name="Tent";type=ttool;wt=6;price=45;desc="A safe place to sleep.";break;
    case ibag:name="Sleeping Bag";type=ttool;wt=3;price=30;desc="Helps you rest better.";break;
    case ivest:name="Safety Vest";type=tgear;wt=1;price=25;prot=3;desc="A little protection.";break;
    case isknife:name="Small Knife";type=tweapon;wt=1;price=8;dmg=6;break;
    case ispear:name="Wooden Spear";type=tweapon;wt=3;price=20;dmg=14;break;
    case ibow:name="Hunting Bow";type=tweapon;wt=3;price=35;dmg=12;desc="Hits from far away.";break;
    case icanned:name="Canned Food";type=tfood;wt=1;price=8;eat=35;break;
    case ijerky:name="Dried Meat";type=tfood;wt=1;price=8;eat=30;break;
    case iberries:name="Berries";type=tfood;wt=1;price=4;eat=12;dr=5;break;
    case iwater:name="Clean Water";type=tdrink;wt=1;price=5;dr=40;break;
    case iraw:name="Raw Meat";type=tfood;wt=1;price=4;eat=25;desc="Cook it first. Raw meat can make you sick.";break;
    case icooked:name="Cooked Meat";type=tfood;wt=1;price=10;eat=40;break;
    case icloth:name="Cloth";type=tmat;wt=1;price=4;desc="Used for crafting.";break;
    case iwood:name="Wood";type=tmat;wt=2;price=3;desc="Used for crafting.";break;
    case imetal:name="Metal Parts";type=tmat;wt=2;price=12;desc="Used for repairs.";break;
    case ifuel:name="Fuel";type=tmat;wt=3;price=20;desc="Fuel for the generator or the boat.";break;
    case inotes:name="Research Notes";type=tres;wt=0;key=1;desc="Notes from the research team.";break;
    case isample:name="Sample Case";type=tres;wt=2;key=1;desc="A case with research samples.";break;
    case ikey:name="Security Key";type=tres;wt=0;key=1;desc="Opens secure doors and the gate.";break;
    case iparts:name="Radio Parts";type=tres;wt=2;price=30;desc="Needed to fix a radio.";break;
    case iradio:name="Repaired Radio";type=tres;wt=3;key=1;desc="A working radio.";break;
    case ifire:name="Campfire";type=ttool;wt=2;desc="Use it when you rest.";break;
    case ishelter:name="Simple Shelter";type=ttool;wt=3;desc="Use it when you rest.";break;
    default:id=-1;
    }
}

bool Item::stack(){return type!=tweapon&&type!=tgear;}

string Item::info(){
    string s;
    if(heal>0) s+="Health +"+num(heal)+". ";
    if(fx&1) s+="Stops bleeding. ";
    if(fx&2) s+="Fixes a hurt leg. ";
    if(fx&4) s+="Helps when sick. ";
    if(eat>0) s+="Hunger -"+num(eat)+". ";
    if(dr>0) s+="Thirst -"+num(dr)+". ";
    if(dmg>0) s+="Damage "+num(dmg)+". ";
    if(prot>0) s+="Protection "+num(prot)+". ";
    if(cap>0) s+="Carry +"+num(cap)+". ";
    s+=desc;
    return s;
}

int Item::sell(){return key?0:price/2;}

int Inventory::size(){return sz(v);}

bool Inventory::add(Item it){
    it.q=1;
    if(it.stack()) rep(i,size()) if(v[i].id==it.id&&v[i].q<99){v[i].q++;return 1;}
    pb(v,it);
    return 1;
}

Item Inventory::remove(int i){
    Item r;
    if(i<0||i>=size()) return r;
    r=v[i];r.q=1;
    if(v[i].q>1){v[i].q--;return r;}
    for(int j=i;j+1<size();j++) v[j]=v[j+1];
    v.resize(size()-1);
    return r;
}

Item Inventory::drop(int i){
    Item r;
    if(i<0||i>=size()) return r;
    r=v[i];
    for(int j=i;j+1<size();j++) v[j]=v[j+1];
    v.resize(size()-1);
    return r;
}

int Inventory::find(int id){rep(i,size()) if(v[i].id==id) return i;return -1;}
int Inventory::cnt(int id){int c=0;rep(i,size()) if(v[i].id==id) c+=v[i].q;return c;}
int Inventory::weight(){int w=0;rep(i,size()) w+=v[i].wt*v[i].q;return w;}

void Inventory::sort(){
    int n=size();
    rep(i,n){
        int b=i;
        for(int j=i+1;j<n;j++) if(v[j].type*100+v[j].id<v[b].type*100+v[b].id) b=j;
        if(b!=i){Item t=v[i];v[i]=v[b];v[b]=t;}
    }
}

void Inventory::show(int cap){
    cout<<"Weight: "<<weight()<<" / "<<cap<<"\n";
    rep(i,size()){
        string s=v[i].name;
        if(v[i].q>1) s+=" x"+num(v[i].q);
        cout<<padl(num(i+1),2)<<". "<<pad(s,22)<<"wt "<<v[i].wt*v[i].q<<"\n";
    }
    if(size()==0) cout<<"(empty)\n";
}
