#include <random>
#include <ctime>
#include <cstdlib>
#include "util.h"

mt19937 rng((unsigned)time(0));

int rnd(int a,int b){
    if(b<=a) return a;
    return a+(int)(rng()%(unsigned)(b-a+1));
}

bool chance(int p){return rnd(1,100)<=p;}

bool sp(char c){return c==' '||c=='\t'||c=='\r'||c=='\n';}

string readline(){
    string s;
    cout<<flush;
    if(!getline(cin,s)){
        cout<<"\n";
        exit(0);
    }
    return s;
}

string trim(string s){
    int i=0,j=sz(s);
    while(i<j&&sp(s[i])) i++;
    while(j>i&&sp(s[j-1])) j--;
    string r;
    for(int k=i;k<j;k++) r+=s[k];
    return r;
}

int readint(){
    string s=trim(readline());
    int n=sz(s),r=0;
    if(n==0||n>9) return -1;
    rep(i,n){
        if(s[i]<'0'||s[i]>'9') return -1;
        r=r*10+s[i]-'0';
    }
    return r;
}

int ask(int a,int b){
    for(;;){
        cout<<"\nChoose: ";
        int c=readint();
        if(c>=a&&c<=b) return c;
        cout<<"Invalid choice.\n";
    }
}

string num(int x){
    if(x==0) return "0";
    bool neg=x<0;
    if(neg) x=-x;
    string s;
    while(x>0){s=char('0'+x%10)+s;x/=10;}
    return neg?"-"+s:s;
}

string pad(string s,int w){while(sz(s)<w) s+=' ';return s;}
string padl(string s,int w){while(sz(s)<w) s=' '+s;return s;}
void line(char c){rep(i,40) cout<<c;cout<<"\n";}
void title(string s){line('=');int k=(40-sz(s))/2;if(k<0) k=0;cout<<string(k,' ')<<s<<"\n";line('=');}
void cont(){cout<<"\nPress Enter to continue...";readline();}

string bar(int a,int b,int w){
    int k=0;
    if(b>0) k=a*w/b;
    if(a>0&&k==0) k=1;
    if(k>w) k=w;
    if(k<0) k=0;
    string s="[";
    rep(i,w) s+=i<k?'#':'-';
    return s+"]";
}

vector<string> split(string s){
    vector<string> r;
    string t;
    rep(i,sz(s)){
        if(sp(s[i])){
            if(sz(t)){pb(r,t);t="";}
        }
        else t+=s[i];
    }
    if(sz(t)) pb(r,t);
    return r;
}

bool isint(string s){
    int n=sz(s),i=0;
    if(n>0&&s[0]=='-') i=1;
    if(i>=n||n-i>9) return 0;
    for(;i<n;i++) if(s[i]<'0'||s[i]>'9') return 0;
    return 1;
}

int toint(string s){
    if(!isint(s)) return 0;
    int i=0,r=0,neg=0;
    if(s[0]=='-') neg=i=1;
    for(;i<sz(s);i++) r=r*10+s[i]-'0';
    return neg?-r:r;
}

string upper(string s){
    rep(i,sz(s)) if(s[i]>='a'&&s[i]<='z') s[i]=s[i]-'a'+'A';
    return s;
}
