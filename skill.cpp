#include "skill.h"

vector<Skill> getskills(){
    vector<Skill> v(nskill);
    v[sfirst].name="First Aid";v[sfirst].lvl=2;v[sfirst].desc="Medical items heal 25% more.";
    v[strack].name="Better Tracking";v[strack].lvl=3;v[strack].desc="You see animals sooner. Fewer surprises on the road.";
    v[squiet].name="Quiet Movement";v[squiet].lvl=4;v[squiet].desc="Animals notice you less. Hiding works better.";
    v[scraft].name="Faster Crafting";v[scraft].lvl=5;v[scraft].desc="Crafting takes half the time.";
    v[srest].name="Stamina Recovery";v[srest].lvl=6;v[srest].desc="You get back stamina 25% faster when you rest.";
    return v;
}
