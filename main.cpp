#include "raylib.h"
#include "arena.h"

using namespace std;

float screenWidth = 800.0;
float screenHeight = 860.0;
float barHeight = 60.0;
Camera2D camera;

int unitsPerTeam = 10000;

double startTime = 0;
double endTime = 0;
double roundTime = 1; // in seconds
double alpha = 0;

bool isPaused = true;

Registry world;

void UpdateDrawFrame(void);
void DrawScoreAndTime();
void DrawRoundSpeed();

int main()
{
    camera.zoom = screenWidth / 1000.0;
    camera.offset = {0, barHeight};

    InitWindow(screenWidth, screenHeight, "arena-viz");

    LoadUnitData("units.csv", world.unitTypes);
    SpawnUnits(world, unitsPerTeam);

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
            
            alpha = accumulator / roundTime;
        }
        else
        {
            if (IsKeyPressed(KEY_SPACE))
            {
                startTime = GetTime();
                SimulateRound(world);
                alpha = 1;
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
    
    BeginMode2D(camera);

    for (int i = 0; i < world.hps.size(); i++)
    {
        float previousX = world.prevXs[i];
        float previousY = world.prevYs[i];
        float currentX = world.xs[i];
        float currentY = world.ys[i];

        Color teamColor;
        if (world.teamIds[i] == 1)
        {
            teamColor = BLUE;
        }
        else
        {
            teamColor = RED;
        }

        float drawPosX = previousX + (currentX - previousX) * alpha;
        float drawPosY = previousY + (currentY - previousY) * alpha;
        Vector2 drawPos = Vector2{drawPosX, drawPosY};

        DrawRectangleV(drawPos, {5,5}, teamColor);
    }
    EndMode2D();

    DrawRectangle(0, 0, screenWidth, barHeight, LIGHTGRAY);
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