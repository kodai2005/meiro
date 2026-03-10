#include <DxLib.h>
#include "Maze.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    ChangeWindowMode(TRUE);
    SetGraphMode(800, 600, 32);
    DxLib_Init();
    SetDrawScreen(DX_SCREEN_BACK);

    const int screenW = 800;
    const int screenH = 600;

    int level = 1;
    Maze maze(15, 15, screenW, screenH);

    while (ProcessMessage() == 0 && ClearDrawScreen() == 0) {
        maze.Update();
        maze.Draw();

        DrawFormatString(10, 10, GetColor(255, 255, 0), _T("Level: %d"), level);

        if (maze.IsGoal()) {
            level++;
            maze = Maze(15 + level * 2, 15 + level * 2, screenW, screenH);
        }

        ScreenFlip();
    }

    DxLib_End();
    return 0;
}
