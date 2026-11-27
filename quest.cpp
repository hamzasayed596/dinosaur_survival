#include "quest.h"
#include "item.h"

Quest::Quest(){
    name=desc="";
    type=tg=req=cur=rxp=ritem=rq=rcr=0;
    done=maj=0;
}

Quest::Quest(string n,string d,int t,int g,int r,int x,int it,int q,int cr,bool m){
    name=n;desc=d;type=t;tg=g;req=r;cur=0;rxp=x;ritem=it;rq=q;rcr=cr;done=0;maj=m;
}

vector<Quest> getquests(){
    vector<Quest> v={
        Quest("Find the Team","Find your team. Five people are lost on the island.",qfind,-1,5,150,ibandage,2,20,1),
        Quest("Get Clean Water","Drink or take clean water from the river.",qdo,adrink,1,30,-1,0,0,1),
        Quest("Find Medical Supplies","Find a First Aid Kit.",qget,ikit,1,40,ibandage,1,0,1),
        Quest("Repair the Radio","Fix a radio with Radio Parts and Metal Parts.",qcraft,iradio,1,60,-1,0,0,1),
        Quest("Reach the Research Center","Follow the Old Road to the research center.",qvisit,sres,1,40,-1,0,0,1),
        Quest("Restore Power","Start the generator at the research center.",qdo,apower,1,80,-1,0,30,1),
        Quest("Open the Security Gate","Open the gate on the road to the radio station.",qdo,agate,1,80,-1,0,0,1),
        Quest("Reach the Radio Station","Get to the radio station in the north.",qvisit,sradio,1,60,-1,0,0,1),
        Quest("Send a Rescue Signal","Use a working radio with power to call for help.",qdo,asignal,1,150,-1,0,0,1),
        Quest("Find the Missing Bag","A team bag fell near the river. Look for it.",qdo,abag,1,30,-1,0,0,0),
        Quest("Help an Injured Survivor","Heal someone who needs help.",qdo,ahelp,1,40,-1,0,0,0),
        Quest("Collect Food","Collect 6 pieces of food.",qget,-1,6,40,ijerky,1,0,0),
        Quest("Find the Mechanic","Alex Carter works near the old camp.",qfind,xalex,1,40,-1,0,0,0),
        Quest("Recover Research Notes","Collect 3 sets of research notes.",qget,inotes,3,60,-1,0,20,0),
        Quest("Find a Safe Camp","Make a camp that animals cannot enter.",qdo,acamp,1,40,-1,0,0,0)};
    return v;
}

string achname(int i){
    const char *s[nach]={"First Steps","Find Your Team","First Aid","Good Supplies","Dinosaur Tracks","Research Notes","Radio Repair","Survivor","Rescue Team","Quiet Steps","Close Call","Safe Camp"};
    if(i<0||i>=nach) return "";
    return s[i];
}

string achdesc(int i){
    const char *s[nach]={
        "Walk 10 steps.","Find all five survivors.","Treat an injury.","Carry 8 different items.",
        "Find animal tracks 3 times.","Find all 3 research notes.","Repair a radio.","Live until day 3.",
        "Reach the best ending.","Hide from an animal 3 times.","Get away from a chasing hunter.","Make a safe camp."};
    if(i<0||i>=nach) return "";
    return s[i];
}

string cluename(int i){
    const char *s[nclue]={"Radio Message","Security Report","Maintenance Record","Research Notes 1","Research Notes 2","Research Notes 3","Personal Letter","Old Road Sign","Security Report 2","Radio Station Log","Maintenance Record 2","Memo"};
    if(i<0||i>=nclue) return "";
    return s[i];
}

string cluetext(int i){
    const char *s[nclue]={
        "Base to rescue team. The storm is very strong. The research center lost power. Do not fly near the east fence.",
        "Storm night. Fence power failed at 2 AM. The gate lock is broken. Guards moved to the south post.",
        "The generator at the research center needs 2 Fuel. The pump is old. Spare Fuel is in the tunnel pump room.",
        "The big hunter, Tyrannosaurus rex, broke the weak fence. It rests near the research center.",
        "Meat eaters follow sound and smell. Stay quiet. Plant eaters only fight if you get too close.",
        "Small hunters fear fire and light. Throw food far away to pull a hunter from you.",
        "To my family: I will stay with the animals until the team comes. Please do not worry. - E.",
        "Old Road: Camp - Research Center - Security Gate - Radio Station. The Mountain Trail is hard, but it has no gate.",
        "The gate needs power and a key. The night guard knows the code. He hid in the guard post.",
        "The antenna works if the island has power. Connect a working radio to send a signal.",
        "The boat at the station dock still works. It needs 3 Fuel.",
        "We ignored the storm warning to finish the survey. The fence repair was late again. This was our mistake."};
    if(i<0||i>=nclue) return "";
    return s[i];
}

string svname(int i){
    const char *s[nsv]={"Jack Miller","Sarah Reed","Alex Carter","Dr. Emily Brooks","Mark Wilson"};
    if(i<0||i>=nsv) return "";
    return s[i];
}

string svrole(int i){
    const char *s[nsv]={"Rescue team member","Wildlife researcher","Mechanic","Paleontologist","Research station guard"};
    if(i<0||i>=nsv) return "";
    return s[i];
}

string sitename(int i){
    const char *s[nsite]={"Crash Site","Abandoned Camp","Storage Area","Research Center","Security Gate","Radio Station"};
    if(i<0||i>=nsite) return "";
    return s[i];
}
