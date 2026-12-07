#include "raylib.h"
#include "arena.h"

using namespace std;

int screenWidth = 1000;
int screenHeight = 1000;
int unitsPerTeam = 10000;

double startTime = 0;
double endTime = 0;
double roundTime = 1; // in seconds

bool isPaused = true;

vector<UnitData> creatureData;
Registry world;

void UpdateDrawFrame(void);
void DrawScoreAndTime();
void DrawRoundSpeed();

int main()
{
    InitWindow(screenWidth, screenHeight, "arena-viz");
    // SetTargetFPS(60);

    LoadUnitData("units.csv", creatureData);
    SpawnUnits(world, creatureData, unitsPerTeam);

    double currentTime = GetTime();
    double accumulator = 0.0;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_A))
        {
            roundTime += 0.25;
        }
        if (IsKeyPressed(KEY_D))
        {
            roundTime -= 0.25;
        }
        if (roundTime > 2.0)
        {
            roundTime = 2;
        }
        else if (roundTime < 0.25)
        {
            roundTime = 0.25;
        }

        if (IsKeyPressed(KEY_P))
        {
            isPaused = !isPaused;
            if (!isPaused)
            {
                currentTime = GetTime();
            }
        }

        if (!isPaused)
        {
            double newTime = GetTime();
            double frameTime = newTime - currentTime;
            if (frameTime > 0.25)
            {
                frameTime = 0.25;
            }
            currentTime = newTime;

            accumulator += frameTime;

            while (accumulator >= roundTime)
            {
                startTime = GetTime();
                SimulateRound(world);
                endTime = GetTime();
                accumulator -= roundTime;
            }
        }
        else
        {
            if (IsKeyPressed(KEY_SPACE))
            {
                startTime = GetTime();
                SimulateRound(world);
                endTime = GetTime();
            }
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

        DrawRectangle(x, y, 2, 2, teamColor);
    }

    DrawRectangle(5, 5, 100, 50, WHITE);
    DrawFPS(10, 10);
    DrawScoreAndTime();
    DrawRoundSpeed();

    EndDrawing();
}

void DrawRoundSpeed()
{
    DrawText(TextFormat("Round time in seconds: %.2f s", roundTime), 10, 30, 20, BLACK);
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