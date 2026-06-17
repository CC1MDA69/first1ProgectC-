#include <iostream>
#include "Maze.h"

using namespace std;

// Вспомогательная функция: заполняет уровень символами из текстового шаблона
// (массив строк) и одновременно ищет на карте точки Q, E и F,
// чтобы автоматически заполнить координаты в структуре Level.
static void FillLevelFromTemplate(Level& level, const char templateRows[MAZE_HEIGHT][MAZE_WIDTH + 1], Point startPos)
{
    level.startPos = startPos;
    level.portalUpPos = Point{ -1, -1 };
    level.portalDownPos = Point{ -1, -1 };
    level.hasFinish = false;

    for (int y = 0; y < MAZE_HEIGHT; y++)
    {
        for (int x = 0; x < MAZE_WIDTH; x++)
        {
            char symbol = templateRows[y][x];
            level.map[y][x] = symbol;

            if (symbol == PORTAL_UP)
            {
                level.portalUpPos = Point{ x, y };
            }
            else if (symbol == PORTAL_DOWN)
            {
                level.portalDownPos = Point{ x, y };
            }
            else if (symbol == FINISH)
            {
                level.hasFinish = true;
            }
        }
    }
}

void GenerateMaze(Maze& maze)
{
    // Уровень 0 (нижний этаж): вход в лабиринт, есть только переход E вниз
    static const char level0[MAZE_HEIGHT][MAZE_WIDTH + 1] =
    {
        "##########",
        "#........#",
        "#.######.#",
        "#.#....#.#",
        "#.#.##.#.#",
        "#.#.#E.#.#",
        "#.#.#.##.#",
        "#.#......#",
        "#........#",
        "##########"
    };

    // Уровень 1 (средний этаж): есть переход Q вверх (обратно на 0)
    // и переход E вниз (на уровень 2)
    static const char level1[MAZE_HEIGHT][MAZE_WIDTH + 1] =
    {
        "##########",
        "#Q.......#",
        "#.######.#",
        "#.#....#.#",
        "#.#.##.#.#",
        "#...#..#.#",
        "#.#.#.##.#",
        "#.#....E.#",
        "#........#",
        "##########"
    };

    // Уровень 2 (верхний этаж): есть переход Q вверх (обратно на 1)
    // и финиш лабиринта F
    static const char level2[MAZE_HEIGHT][MAZE_WIDTH + 1] =
    {
        "##########",
        "#Q.......#",
        "#.######.#",
        "#.#....#.#",
        "#.#.##.#.#",
        "#.#.#..#.#",
        "#.#.#.##.#",
        "#.#.....F#",
        "#........#",
        "##########"
    };

    FillLevelFromTemplate(maze.levels[0], level0, Point{ 1, 1 });
    FillLevelFromTemplate(maze.levels[1], level1, Point{ 8, 1 });
    FillLevelFromTemplate(maze.levels[2], level2, Point{ 8, 1 });
}

bool IsInsideBounds(int x, int y)
{
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT;
}

bool IsWall(const Maze& maze, int levelIndex, int x, int y)
{
    if (!IsInsideBounds(x, y))
    {
        return true; // всё, что за границами карты, считается стеной
    }
    return maze.levels[levelIndex].map[y][x] == WALL;
}

void PrintLevel(const Level& level, int currentLevelIndex, Point playerPos)
{
    cout << "===== Уровень лабиринта: " << (currentLevelIndex + 1) << " из " << LEVEL_COUNT << " =====" << endl;

    for (int y = 0; y < MAZE_HEIGHT; y++)
    {
        for (int x = 0; x < MAZE_WIDTH; x++)
        {
            if (x == playerPos.x && y == playerPos.y)
            {
                cout << '@'; // текущее положение игрока
            }
            else
            {
                cout << level.map[y][x];
            }
        }
        cout << endl;
    }

    cout << "------------------------------------------" << endl;
    cout << "Обозначения: # стена, . проход, @ игрок" << endl;
    if (level.portalUpPos.x != -1)
    {
        cout << "Q - переход на этаж выше (клавиша Q)" << endl;
    }
    if (level.portalDownPos.x != -1)
    {
        cout << "E - переход на этаж ниже (клавиша E)" << endl;
    }
    if (level.hasFinish)
    {
        cout << "F - выход из лабиринта (победа)" << endl;
    }
    cout << "------------------------------------------" << endl;
}
