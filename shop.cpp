#include "shop.h"
#include "util.h"

void Shop::setup(){
    int a[16]={ibandage,ikit,ipills,icanned,ijerky,iwater,icloth,irope,imatches,iknife,iflash,icompass,itent,ibag,ivest,ibow};
    st.clear();
    rep(i,16) pb(st,a[i]);
}

int Shop::price(int id){return Item(id).price;}

void Shop::buy(Player &p,int i){
    Item it(st[i]);
    int c=price(it.id);
    if(p.credits<c){cout<<"You do not have enough credits.\n";return;}
    if(p.weight()+it.wt>p.cap()){cout<<"You cannot carry that. It is too heavy.\n";return;}
    p.credits-=c;
    p.inv.add(it);
    p.onget(it.id,1);
    cout<<"You trade for "<<it.name<<" ("<<c<<" credits).\n";
}

void Shop::sell(Player &p){
    for(;;){
        cout<<"\n";
        title("GIVE SUPPLIES");
        cout<<"Credits: "<<p.credits<<"\n\n";
        int n=0;
        rep(i,p.inv.size()){
            Item &it=p.inv.v[i];
            if(it.key) continue;
            cout<<padl(num(i+1),2)<<". "<<pad(it.name+" x"+num(it.q),24)<<padl(num(it.sell()),4)<<" credits each\n";
            n++;
        }
        if(n==0){cout<<"You have nothing to trade.\n";return;}
        cout<<" 0. Back\n";
        int c=ask(0,p.inv.size());
        if(c==0) return;
        if(p.inv.v[c-1].key){cout<<"You cannot give that away.\n";continue;}
        Item it=p.inv.remove(c-1);
        p.credits+=it.sell();
        cout<<"You give "<<it.name<<" and get "<<it.sell()<<" credits.\n";
    }
}

void Shop::run(Player &p,string who){
    int n=sz(st);
    while(1){
        cout<<"\n";
        title("TRADING");
        cout<<who<<" shares what the team has.\n";
        cout<<"Credits: "<<p.credits<<"   Weight: "<<p.weight()<<"/"<<p.cap()<<"\n\n";
        rep(i,n){
            Item it(st[i]);
            cout<<padl(num(i+1),2)<<". "<<pad(it.name,16)<<padl(num(price(it.id)),4)<<"  "<<it.info()<<"\n";
        }
        cout<<"\n"<<padl(num(n+1),2)<<". Give supplies for credits\n";
        cout<<" 0. Leave\n";
        int c=ask(0,n+1);
        if(c==0) return;
        if(c==n+1) sell(p);
        else buy(p,c-1);
    }
}
