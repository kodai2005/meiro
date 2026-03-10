#pragma once
#include <vector>

class Maze {
private:
    int width, height;
    std::vector<std::vector<int>> map;
    int playerX, playerY;
    int goalX, goalY;
    int offsetX, offsetY; // スクロール用
    int screenW, screenH;
    int CELL_SIZE;

public:
    Maze(int w, int h, int screenWidth, int screenHeight);
    void Generate();
    void Draw();
    void Update();
    bool IsGoal() const;
};
