#include "raylib.h"
#include "arena.h"

using namespace std;

int screenWidth = 1000;
int screenHeight = 1000;
int unitsPerTeam = 10000;

vector<UnitData> creatureData;
Registry world;

void UpdateDrawFrame(void);
void DrawScore();

int main()
{
    InitWindow(screenWidth, screenHeight, "arena-viz");
    SetTargetFPS(60);

    LoadUnitData("units.csv", creatureData);
    SpawnUnits(world, creatureData, unitsPerTeam);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_SPACE))
        {
            SimulateRound(world);
        }

        UpdateDrawFrame();
    }

    CloseWindow();

    return 0;
}

void UpdateDrawFrame(void)
{
    BeginDrawing();

    ClearBackground(WHITE);

    for (int i = 0; i < world.hps.size(); i++)
    {
        int x = world.xs[i];
        int y = world.ys[i];
        Color teamColor;
        if (world.teamIds[i] == 1)
        {
            teamColor = BLUE;
        }
        else
        {
            teamColor = RED;
        }

        DrawPixel(x,y,teamColor);
    }

    DrawFPS(10, 10);
    DrawScore();

    EndDrawing();
}

void DrawScore()
{
    int teamRed = 0;
    int teamBlue = 0;

    for (int i = 0; i < world.hps.size(); i++)
    {

        if (world.teamIds[i] == 1)
        {
            teamBlue++;
        }
        else
        {
            teamRed++;
        }
    }
    DrawText(TextFormat("BLUE %d : RED %d", teamBlue, teamRed), screenWidth / 2, 10, 20, BLACK);
}