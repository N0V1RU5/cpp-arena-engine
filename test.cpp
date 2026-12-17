#include <iostream>
#include "arena.h"

using namespace std;

int main(){
    vector<UnitData> creatureData;
    Registry world;
    
    LoadUnitData("units.csv", creatureData);

    // archer
    world.hps.push_back(creatureData[0].hp);
    world.states.push_back(State::IDLE);
    world.teamIds.push_back(1);
    world.baseStats.push_back(&creatureData[0]);
    world.prevXs.push_back(40);
    world.prevYs.push_back(500);
    world.xs.push_back(40);
    world.ys.push_back(500);

    // goblin
    world.hps.push_back(creatureData[1].hp);
    world.states.push_back(State::IDLE);
    world.teamIds.push_back(2);
    world.baseStats.push_back(&creatureData[1]);
    world.prevXs.push_back(125);
    world.prevYs.push_back(500);
    world.xs.push_back(125);
    world.ys.push_back(500);

    SimulateRound(world);
    SimulateRound(world);

    if(world.states[0] == State::ATTACK){
        cout << "PASS";
    } else {
        cout << "FAIL: archer did not find target in range";
    }
}