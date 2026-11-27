#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

#define rep(i,n) for(int i=0;i<(n);i++)
#define sz(x) (int)(x).size()
#define pb(v,x) (v).insert((v).end(),(x))

int rnd(int a,int b);
bool chance(int p);
string readline();
int readint();
int ask(int a,int b);
string trim(string s);
string num(int x);
string pad(string s,int w);
string padl(string s,int w);
string bar(int a,int b,int w);
string upper(string s);
vector<string> split(string s);
bool isint(string s);
int toint(string s);
void line(char c);
void title(string s);
void cont();
