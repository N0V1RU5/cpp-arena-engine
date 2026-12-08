#pragma once

#include <vector>
#include <string>
#include <algorithm>

// each unit has data saved in this structure
struct UnitData
{
    std::string name;
    float hp;
    int speed;
    int damage;
    int critChance;
    int dodgeChance;
    float attackRange;
};


// each unit can have one of these states
enum class State
{
    IDLE,
    ATTACK,
    DEAD,
    VICTORY
};

// a registry of all things in the engine
struct Registry
{
    std::vector<float> hps;
    std::vector<State> states;
    std::vector<int> teamIds;
    std::vector<const UnitData *> baseStats;

    std::vector<float> xs;
    std::vector<float> ys;

    std::vector<float> prevXs;
    std::vector<float> prevYs;
};


// grid structure, thats 20*20 squares, each square is 50*50 int big
struct Grid
{
    std::vector<std::vector<int>> cells;
    int cellSize = 50;
    int cols = 20;

    // set cells to 400, because 20*20 = 400
    Grid()
    {
        cells.resize(400);
    }

    // get an index of a cell
    int GetCellIndex(float x, float y)
    {
        return GetRow(y) * cols + GetCol(x);
    }

    int GetCol(float x)
    {
        int col = x / cellSize;
        return std::max(0, std::min(col, cols - 1));
    }

    int GetRow(float y)
    {
        int row = y / cellSize;
        return std::max(0, std::min(row, (int)(cells.size() / cols) - 1));
    }
};

int GetRandomNumber(int min, int max);

void CleanupDeadUnits(Registry &world);

void BattleSystem(Registry &world, Grid &grid);
void MovementSystem(Registry& world);

void LoadUnitData(std::string filename, std::vector<UnitData>& creatureData);
void SpawnUnits(Registry& world, const std::vector<UnitData>& creatureData, int numUnitsPerTeam);
void SimulateBattle(Registry& world, int rounds);
void SimulateRound(Registry& world);
