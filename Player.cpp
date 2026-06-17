#include "Player.h"

Player CreatePlayer(const Maze& maze)
{
    Player player;
    player.currentLevel = 0;
    player.x = maze.levels[0].startPos.x;
    player.y = maze.levels[0].startPos.y;
    return player;
}

bool TryMovePlayer(Player& player, const Maze& maze, int dx, int dy)
{
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (IsWall(maze, player.currentLevel, newX, newY))
    {
        return false; // упёрлись в стену или в границу карты
    }

    player.x = newX;
    player.y = newY;
    return true;
}

bool TryChangeLevel(Player& player, const Maze& maze, char direction)
{
    const Level& level = maze.levels[player.currentLevel];

    if (direction == PORTAL_UP)
    {
        // переход возможен только если игрок стоит на клетке Q
        bool standingOnPortal = (level.portalUpPos.x == player.x && level.portalUpPos.y == player.y);
        bool canGoUp = (player.currentLevel > 0);

        if (standingOnPortal && canGoUp)
        {
            player.currentLevel--;
            // на новом уровне игрок появляется в точке выхода E этого уровня,
            // если она есть, иначе — в стартовой точке уровня
            Point arrival = maze.levels[player.currentLevel].portalDownPos;
            if (arrival.x == -1)
            {
                arrival = maze.levels[player.currentLevel].startPos;
            }
            player.x = arrival.x;
            player.y = arrival.y;
            return true;
        }
    }
    else if (direction == PORTAL_DOWN)
    {
        bool standingOnPortal = (level.portalDownPos.x == player.x && level.portalDownPos.y == player.y);
        bool canGoDown = (player.currentLevel < LEVEL_COUNT - 1);

        if (standingOnPortal && canGoDown)
        {
            player.currentLevel++;
            Point arrival = maze.levels[player.currentLevel].portalUpPos;
            if (arrival.x == -1)
            {
                arrival = maze.levels[player.currentLevel].startPos;
            }
            player.x = arrival.x;
            player.y = arrival.y;
            return true;
        }
    }

    return false;
}

bool IsPlayerOnFinish(const Player& player, const Maze& maze)
{
    const Level& level = maze.levels[player.currentLevel];
    return level.map[player.y][player.x] == FINISH;
}
