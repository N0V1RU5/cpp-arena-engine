#include "arena.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

int unitsPerTeam = 10000;

// main function, with a chrono timer, to calculate how long each 10 000 vs 10 000 units fights were long in ms
int main()
{
    Registry world;

    LoadUnitData("units.csv", world.unitTypes);
    SpawnUnits(world, unitsPerTeam);
    SimulateBattle(world, 10);
};