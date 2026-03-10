#include "Maze.h"
#include <DxLib.h>
#include <stack>
#include <utility>
#include <cstdlib>
#include <algorithm>
#include <random>   // Å© std::shuffle óp

Maze::Maze(int w, int h, int screenWidth, int screenHeight)
    : width(w), height(h), screenW(screenWidth), screenH(screenHeight)
{
    CELL_SIZE = 32;
    offsetX = offsetY = 0;
    Generate();
    playerX = playerY = 1;
}

void Maze::Generate() {
    map.assign(height, std::vector<int>(width, 1));

    // äOògÇï«Ç∆ÇµÇƒê›íË
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
                map[y][x] = 1;
        }
    }

    // ñ¿òHê∂ê¨Åiê[Ç≥óDêÊíTçıÅj
    std::stack<std::pair<int, int>> stk;
    stk.push({ 1,1 });
    map[1][1] = 0;

    int dx[4] = { 0, 0, 1, -1 };
    int dy[4] = { -1, 1, 0, 0 };
    std::random_device rd;
    std::mt19937 mt(rd());

    while (!stk.empty()) {
        auto [x, y] = stk.top();
        std::vector<int> dirs = { 0,1,2,3 };
        std::shuffle(dirs.begin(), dirs.end(), mt); // Å© èCê≥î≈

        bool moved = false;
        for (int d : dirs) {
            int nx = x + dx[d] * 2;
            int ny = y + dy[d] * 2;
            if (nx > 0 && ny > 0 && nx < width - 1 && ny < height - 1 && map[ny][nx] == 1) {
                map[y + dy[d]][x + dx[d]] = 0;
                map[ny][nx] = 0;
                stk.push({ nx, ny });
                moved = true;
                break;
            }
        }
        if (!moved) stk.pop();
    }

    // ÉSÅ[Éãà íuÅiâEâ∫ãﬂÇ≠Åj
    goalX = width - 2;
    goalY = height - 2;
}

void Maze::Draw() {
    offsetX = playerX * CELL_SIZE - screenW / 2 + CELL_SIZE / 2;
    offsetY = playerY * CELL_SIZE - screenH / 2 + CELL_SIZE / 2;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int px = x * CELL_SIZE - offsetX;
            int py = y * CELL_SIZE - offsetY;
            if (px + CELL_SIZE < 0 || py + CELL_SIZE < 0 || px > screenW || py > screenH)
                continue;

            if (map[y][x] == 1) {
                // äOògÇîZÇ¢ê¬Ç≈ï`âÊ
                if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
                    DrawBox(px, py, px + CELL_SIZE, py + CELL_SIZE, GetColor(0, 0, 255), true);
                else
                    DrawBox(px, py, px + CELL_SIZE, py + CELL_SIZE, GetColor(0, 0, 200), true);
            }
        }
    }

    // ÉvÉåÉCÉÑÅ[
    DrawBox(playerX * CELL_SIZE - offsetX, playerY * CELL_SIZE - offsetY,
        (playerX + 1) * CELL_SIZE - offsetX, (playerY + 1) * CELL_SIZE - offsetY,
        GetColor(255, 0, 0), true);

    // ÉSÅ[Éã
    DrawBox(goalX * CELL_SIZE - offsetX, goalY * CELL_SIZE - offsetY,
        (goalX + 1) * CELL_SIZE - offsetX, (goalY + 1) * CELL_SIZE - offsetY,
        GetColor(0, 255, 0), true);
}

void Maze::Update() {
    static int moveTimer = 0;
    const int MOVE_INTERVAL = 8; // è¨Ç≥Ç¢ÇŸÇ«ë¨Ç¢

    if (moveTimer > 0) {
        moveTimer--;
        return;
    }

    if (CheckHitKey(KEY_INPUT_W)) {
        if (map[playerY - 1][playerX] == 0) {
            playerY--;
            moveTimer = MOVE_INTERVAL;
        }
    }
    else if (CheckHitKey(KEY_INPUT_S)) {
        if (map[playerY + 1][playerX] == 0) {
            playerY++;
            moveTimer = MOVE_INTERVAL;
        }
    }
    else if (CheckHitKey(KEY_INPUT_A)) {
        if (map[playerY][playerX - 1] == 0) {
            playerX--;
            moveTimer = MOVE_INTERVAL;
        }
    }
    else if (CheckHitKey(KEY_INPUT_D)) {
        if (map[playerY][playerX + 1] == 0) {
            playerX++;
            moveTimer = MOVE_INTERVAL;
        }
    }
}


bool Maze::IsGoal() const {
    return playerX == goalX && playerY == goalY;
}
