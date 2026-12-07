#include "game_functions.h"




int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Trigonometry");
    SetTargetFPS(60);

    int currentTask = 1;

    //Task 3
    float A = 150;
    float c = 0;

    //Task 4
    float r4 = 150;

    //Task 5
    float r5 = 150;

    //Task 6
    float r6 = 150;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ONE)) currentTask = 1;
        if (IsKeyPressed(KEY_TWO)) currentTask = 2;
        if (IsKeyPressed(KEY_THREE)) currentTask = 3;
        if (IsKeyPressed(KEY_FOUR)) currentTask = 4;
        if (IsKeyPressed(KEY_FIVE)) currentTask = 5;
        if (IsKeyPressed(KEY_SIX)) currentTask = 6;

        BeginDrawing();

        ClearBackground(BLACK);

        switch (currentTask)
        {
            case 1:
                Task1();
                DrawText("Task 1 - Circle: blue = cosine, red = sine", 10, 10, 20, WHITE);
                break;

            case 2:
                Task2();
                DrawText("Task 2 - Sine wave", 10, 10, 20, WHITE);
                break;

            case 3:
                if (IsKeyDown(KEY_UP) && A < 300)
                {
                    A++;
                }

                if (IsKeyDown(KEY_DOWN) && A > 0)
                {
                    A--;
                }

                if (IsKeyDown(KEY_LEFT))
                {
                    c -= 0.03f;
                }

                if (IsKeyDown(KEY_RIGHT))
                {
                    c += 0.01f;
                }

                Task3(A, c);
                DrawText("Task 3 - Up/Down: amplitude | Left/Right: phase", 10, 10, 20, WHITE);
                DrawText(TextFormat("Amplitude: %.0f | Phase: %.2f rad | Gray: reference", A, c), 10, 35, 20, WHITE);
                break;

            case 4:
                if (IsKeyDown(KEY_UP) && r4 < 300)
                {
                    r4++;
                }

                if (IsKeyDown(KEY_DOWN) && r4 > 1)
                {
                    r4--;
                }

                Task4(r4);
                DrawText(TextFormat("Task 4 - Up/Down: radius (%.0f)", r4), 10, 10, 20, WHITE);
                break;

            case 5:
                if (IsKeyDown(KEY_UP) && r5 < 300)
                {
                    r5++;
                }

                if (IsKeyDown(KEY_DOWN) && r5 > 1)
                {
                    r5--;
                }

                Task5(r5);
                DrawText(TextFormat("Task 5 - Up/Down: corner radius (%.0f)", r5), 10, 10, 20, WHITE);
                break;

            case 6:
                if (IsKeyDown(KEY_UP) && r6 < 300)
                {
                    r6++;
                }

                if (IsKeyDown(KEY_DOWN) && r6 > 1)
                {
                    r6--;
                }

                Task6(r6);
                DrawText(TextFormat("Task 6 - Up/Down: corner radius (%.0f)", r6), 10, 10, 20, WHITE);
                break;
        }

        DrawText("1-6: Switch task | ESC: Exit", 10, screenHeight - 25, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
