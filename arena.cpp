#include "arena.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <random>
#include <chrono>
#include <cmath>

using namespace std;

// random number generator for int
int GetRandomNumber(int min, int max)
{
    // static aka only one instance is created
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);
    return distrib(gen);
}

// one of the most important functions, all units here fight with enemies in the grid cells around them, how many cells depends on their attack range
void BattleSystem(Registry &world, Grid &grid)
{
    for (int i = 0; i < world.hps.size(); i++)
    {
        const UnitData &attackerStats = world.unitTypes[world.typeIds[i]];
        if (world.hps[i] <= 0)
        {
            world.states[i] = State::DEAD;
            continue;
        }
        switch (world.states[i])
        {
        case State::IDLE:
            world.states[i] = State::ATTACK;
            break;
        case State::ATTACK:
        {
            bool foundTarget = false;
            int myCol = grid.GetCol(world.xs[i]);
            int myRow = grid.GetRow(world.ys[i]);

            // how many cells to check on each side, so the whole attack range is covered (range 50 = 1, 60 and 100 = 2)
            float attackRange = attackerStats.attackRange;
            float cellSize = grid.cellSize;
            int numCellsCheck = ceil(attackRange / cellSize);

            // own cell, then neighbours in range, stop after the first attack
            for (int n = 0; n <= numCellsCheck && !foundTarget; n++)
            {
                for (int row = myRow - n; row <= myRow + n && !foundTarget; row++)
                {
                    if (row < 0 || row >= (int)(grid.cells.size() / grid.cols))
                    {
                        continue;
                    }
                    for (int col = myCol - n; col <= myCol + n && !foundTarget; col++)
                    {
                        if (col < 0 || col >= grid.cols)
                        {
                            continue;
                        }

                        // check if we are checking only edge of the square, we already checked everything inside
                        if(max(abs(myRow - row), abs(myCol - col)) != n){
                            continue;
                        }

                        int aroundCell = row * grid.cols + col;
                        for (int j : grid.cells[aroundCell])
                        {
                            const UnitData &defenderStats = world.unitTypes[world.typeIds[j]];
                            if ((i == j) || (world.teamIds[j] == world.teamIds[i]) || (world.states[j] == State::DEAD))
                            {
                                continue;
                            }

                            float dx = world.xs[j] - world.xs[i];
                            float dy = world.ys[j] - world.ys[i];
                            float distSq = dx * dx + dy * dy;
                            float rangeSq = attackerStats.attackRange * attackerStats.attackRange;

                            if (distSq > rangeSq)
                            {
                                continue;
                            }

                            if (GetRandomNumber(1, 100) <= defenderStats.dodgeChance)
                            {
                                foundTarget = true;
                                break;
                            }

                            int actualDamage = attackerStats.damage;

                            if (GetRandomNumber(1, 100) <= attackerStats.critChance)
                            {
                                actualDamage *= 2;
                            }

                            if (world.hps[j] - actualDamage <= 0)
                            {
                                world.hps[j] = 0;
                                world.states[j] = State::DEAD;
                                foundTarget = true;
                                break;
                            }
                            world.hps[j] -= actualDamage;
                            foundTarget = true;
                            break;
                        }
                    }
                }
            }

            if (!foundTarget)
            {
                world.states[i] = State::VICTORY;
            }
            break;
        }

        case State::DEAD:
            break;

        case State::VICTORY:
            break;

        default:
            cout << "default case";
            break;
        }
    }
}

// if unit won (has State::VICTORY), they randomly walk and try to find another enemy
void MovementSystem(Registry &world)
{
    for (int i = 0; i < world.hps.size(); i++)
    {
        const UnitData &stats = world.unitTypes[world.typeIds[i]];
        if (world.states[i] == State::DEAD)
        {
            continue;
        }
        if (world.states[i] == State::VICTORY)
        {
            world.xs[i] = clamp(world.xs[i] + GetRandomNumber(-stats.speed, stats.speed), 0.0f, 1000.0f);
            world.ys[i] = clamp(world.ys[i] + GetRandomNumber(-stats.speed, stats.speed), 0.0f, 1000.0f);

            world.states[i] = State::IDLE;
        }
    }
}

// custom garbage collector, to delete dead units from Registry
void CleanupDeadUnits(Registry &world)
{
    for (int k = (int)world.hps.size() - 1; k >= 0; k--)
    {
        if (world.states[k] == State::DEAD)
        {
            world.hps[k] = world.hps.back();
            world.hps.pop_back();

            world.typeIds[k] = world.typeIds.back();
            world.typeIds.pop_back();

            world.states[k] = world.states.back();
            world.states.pop_back();

            world.teamIds[k] = world.teamIds.back();
            world.teamIds.pop_back();

            world.prevXs[k] = world.prevXs.back();
            world.prevXs.pop_back();
            world.prevYs[k] = world.prevYs.back();
            world.prevYs.pop_back();

            world.xs[k] = world.xs.back();
            world.xs.pop_back();
            world.ys[k] = world.ys.back();
            world.ys.pop_back();
        }
    }
};

void LoadUnitData(string filename, vector<UnitData> &unitTypes)
{
    // loading data from csv
    fstream file(filename);

    string row;
    // first line skip
    getline(file, row);
    while (getline(file, row))
    {
        if(!row.empty() && row.back() == '\r'){
            row.pop_back();
        }
        if (row.empty())
        {
            continue;
        }

        stringstream ss(row);
        string nameStr, hpStr, speedStr, damageStr, critStr, dodgeStr, rangeStr;

        getline(ss, nameStr, ',');
        getline(ss, hpStr, ',');
        getline(ss, speedStr, ',');
        getline(ss, damageStr, ',');
        getline(ss, critStr, ',');
        getline(ss, dodgeStr, ',');
        getline(ss, rangeStr, ',');

        UnitData newUnit;
        newUnit.name = nameStr;
        newUnit.hp = stof(hpStr);
        newUnit.speed = stoi(speedStr);
        newUnit.damage = stoi(damageStr);
        newUnit.critChance = stoi(critStr);
        newUnit.dodgeChance = stoi(dodgeStr);
        newUnit.attackRange = stof(rangeStr);

        unitTypes.push_back(newUnit);
    }
}

void SpawnUnits(Registry &world, int numUnitsPerTeam)
{
    // loading all units
    for (int i = 0; i < numUnitsPerTeam; i++)
    {
        int teamOneX = GetRandomNumber(0, 1000);
        int teamOneY = GetRandomNumber(0, 1000);
        int teamTwoX = GetRandomNumber(0, 1000);
        int teamTwoY = GetRandomNumber(0, 1000);

        world.typeIds.push_back(0);
        world.hps.push_back(world.unitTypes[0].hp);
        world.states.push_back(State::IDLE);
        world.teamIds.push_back(1);
        world.prevXs.push_back(teamOneX);
        world.prevYs.push_back(teamOneY);
        world.xs.push_back(teamOneX);
        world.ys.push_back(teamOneY);

        world.typeIds.push_back(1);
        world.hps.push_back(world.unitTypes[1].hp);
        world.states.push_back(State::IDLE);
        world.teamIds.push_back(2);
        world.prevXs.push_back(teamTwoX);
        world.prevYs.push_back(teamTwoY);
        world.xs.push_back(teamTwoX);
        world.ys.push_back(teamTwoY);
    }
}

void SimulateRound(Registry &world)
{
    Grid grid;
    for (int i = 0; i < world.hps.size(); i++)
    {
        if (world.states[i] != State::DEAD)
        {
            int cellIndex = grid.GetCellIndex(world.xs[i], world.ys[i]);
            grid.cells[cellIndex].push_back(i);
            world.prevXs[i] = world.xs[i];
            world.prevYs[i] = world.ys[i];
        }
    }
    BattleSystem(world, grid);
    MovementSystem(world);
    CleanupDeadUnits(world);
}

void SimulateBattle(Registry &world, int rounds)
{
    // simulating X rounds of battle, with ms chrono counter
    for (int turn = 1; turn <= rounds; turn++)
    {
        cout << "--- ROUND " << turn << " ---" << endl;
        auto start = chrono::high_resolution_clock::now();
        SimulateRound(world);
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, std::milli> ms_double = end - start;
        cout << "Round " << turn << " was " << ms_double.count() << " ms." << endl;
    }

    int teamOne = 0;
    int teamTwo = 0;
    for (int i = 0; i < world.teamIds.size(); i++)
    {
        if (world.teamIds[i] == 1)
        {
            teamOne++;
        }
        else if (world.teamIds[i] == 2)
        {
            teamTwo++;
        }
    }
    if (teamOne > teamTwo)
    {
        cout << "TEAM ONE WON!!! " << teamOne << " : " << teamTwo << endl;
    }
    else if (teamOne == teamTwo)
    {
        cout << "IT WAS A DRAW!!! " << teamOne << " : " << teamTwo << endl;
    }
    else
    {
        cout << "TEAM TWO WON!!! " << teamTwo << " : " << teamOne << endl;
    }
}