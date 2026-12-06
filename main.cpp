#include "raylib.h"
#include "arena.h"

using namespace std;

int screenWidth = 1000;
int screenHeight = 1000;
int unitsPerTeam = 10000;

double startTime = 0;
double endTime = 0;

vector<UnitData> creatureData;
Registry world;

void UpdateDrawFrame(void);
void DrawScoreAndTime();

int main()
{
    InitWindow(screenWidth, screenHeight, "arena-viz");
    //SetTargetFPS(60);

    LoadUnitData("units.csv", creatureData);
    SpawnUnits(world, creatureData, unitsPerTeam);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_SPACE))
        {
            startTime = GetTime();
            SimulateRound(world);
            endTime = GetTime();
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

        DrawRectangle(x,y,2,2,teamColor);
    }

    DrawRectangle(5,5,80,30,WHITE);
    DrawFPS(10, 10);
    DrawScoreAndTime();

    EndDrawing();
}

void DrawScoreAndTime()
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

    double elapsedMs = (endTime - startTime) * 1000.0;
    DrawText(TextFormat("last round: %.3f ms", elapsedMs), screenWidth / 2, 30, 20, BLACK);
}