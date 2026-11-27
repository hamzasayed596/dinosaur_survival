#pragma once
#include <string>
#include <vector>
using namespace std;

enum{ttool,tweapon,tmed,tfood,tdrink,tmat,tgear,tres};

enum{
    iknife,iaxe,irope,iflash,icompass,imatches,
    ibandage,ikit,ipills,
    ipack,ibottle,itent,ibag,ivest,
    isknife,ispear,ibow,
    icanned,ijerky,iberries,iwater,iraw,icooked,
    icloth,iwood,imetal,ifuel,
    inotes,isample,ikey,iparts,iradio,
    ifire,ishelter,
    nitems
};

class Item{
public:
    int id,type,wt,price,heal,eat,dr,dmg,prot,cap,fx,q;
    bool key;
    string name,desc;
    Item();
    Item(int i);
    bool stack();
    string info();
    int sell();
};

class Inventory{
public:
    vector<Item> v;
    int size();
    bool add(Item it);
    Item remove(int i);
    Item drop(int i);
    int find(int id);
    int cnt(int id);
    int weight();
    void sort();
    void show(int cap);
};
