#pragma once

// Размеры сетки для одного уровня
const int MAZE_WIDTH = 10;
const int MAZE_HEIGHT = 10;
const int LEVEL_COUNT = 3;

// Символы, из которых состоит карта уровня
const char WALL = '#';
const char FLOOR = '.';
const char PORTAL_UP = 'Q';    // переход на уровень выше (этаж)
const char PORTAL_DOWN = 'E';  // переход на уровень ниже (этаж)
const char FINISH = 'F';       // финиш лабиринта

// Структура координаты (положение на карте уровня)
struct Point
{
    int x;
    int y;
};

// Структура "Уровень лабиринта" — карта 10x10 плюс
// информация о точках перехода и финише
struct Level
{
    char map[MAZE_HEIGHT][MAZE_WIDTH];
    Point startPos;        // точка, в которую игрок попадает при входе на уровень
    Point portalUpPos;     // координаты клетки Q (если нет — {-1,-1})
    Point portalDownPos;   // координаты клетки E (если нет — {-1,-1})
    bool hasFinish;        // признак того, что на этом уровне есть финиш лабиринта
};

// Структура "Лабиринт" — массив уровней (кубический лабиринт)
struct Maze
{
    Level levels[LEVEL_COUNT];
};

// Заполняет все уровни лабиринта заранее заданными картами
void GenerateMaze(Maze& maze);

// Выводит на экран карту текущего уровня с учётом позиции игрока
void PrintLevel(const Level& level, int currentLevelIndex, Point playerPos);

// Проверяет, является ли клетка (x, y) на уровне levelIndex стеной
bool IsWall(const Maze& maze, int levelIndex, int x, int y);

// Проверяет, что координаты (x, y) находятся в границах карты
bool IsInsideBounds(int x, int y);
