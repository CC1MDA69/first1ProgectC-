#pragma once

#include "Maze.h"

// Структура "Игрок" — координаты на текущей карте и номер этажа,
// на котором игрок находится сейчас
struct Player
{
    int x;
    int y;
    int currentLevel;
};

// Создаёт игрока в начальной точке самого первого уровня лабиринта
Player CreatePlayer(const Maze& maze);

// Пытается передвинуть игрока на одну клетку в направлении (dx, dy).
// Если в этом направлении стена или выход за границы — игрок не двигается.
// Возвращает true, если перемещение произошло.
bool TryMovePlayer(Player& player, const Maze& maze, int dx, int dy);

// Пытается переместить игрока на другой этаж лабиринта, если он стоит
// на клетке-портале (Q или E). Возвращает true, если переход произошёл.
bool TryChangeLevel(Player& player, const Maze& maze, char direction);

// Проверяет, стоит ли игрок на клетке финиша (F) на текущем уровне
bool IsPlayerOnFinish(const Player& player, const Maze& maze);
