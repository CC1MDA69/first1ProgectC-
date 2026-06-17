#include <iostream>
#include <limits>
#include "Game.h"
#include "Maze.h"
#include "Player.h"
#include "FileManager.h"

using namespace std;

const string SAVE_FILE_NAME = "save.txt";

// Очищает экран консоли (несколько переносов строки — простой
// и универсальный способ, не зависящий от системных команд)
static void ClearScreen()
{
    for (int i = 0; i < 30; i++)
    {
        cout << endl;
    }
}

// Обрабатывает один ввод пользователя за игровым процессом.
// Возвращает false, если пользователь захотел выйти в главное меню.
static bool HandlePlayerInput(char input, Player& player, const Maze& maze)
{
    switch (input)
    {
    case 'w': case 'W':
        TryMovePlayer(player, maze, 0, -1);
        break;
    case 's': case 'S':
        TryMovePlayer(player, maze, 0, 1);
        break;
    case 'a': case 'A':
        TryMovePlayer(player, maze, -1, 0);
        break;
    case 'd': case 'D':
        TryMovePlayer(player, maze, 1, 0);
        break;
    case 'q': case 'Q':
        TryChangeLevel(player, maze, PORTAL_UP);
        break;
    case 'e': case 'E':
        TryChangeLevel(player, maze, PORTAL_DOWN);
        break;
    case 'i': case 'I':
        SaveProgress(player, SAVE_FILE_NAME);
        break;
    case 'x': case 'X':
        return false; // выход в главное меню
    default:
        cout << "Неизвестная команда. Доступные клавиши: W A S D, Q, E, I, X." << endl;
        break;
    }
    return true;
}

void RunGameSession(bool startFromSave)
{
    Maze maze;
    GenerateMaze(maze);

    Player player = CreatePlayer(maze);

    if (startFromSave)
    {
        LoadProgress(player, SAVE_FILE_NAME);
    }

    bool playing = true;
    while (playing)
    {
        ClearScreen();

        const Level& level = maze.levels[player.currentLevel];
        PrintLevel(level, player.currentLevel, Point{ player.x, player.y });

        if (IsPlayerOnFinish(player, maze))
        {
            cout << endl << "*** Поздравляем! Вы нашли выход из лабиринта! ***" << endl;
            cout << "Нажмите Enter, чтобы вернуться в главное меню...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            playing = false;
            break;
        }

        cout << endl;
        cout << "Управление: W A S D - движение, Q/E - переход между этажами," << endl;
        cout << "I - сохранить игру, X - выйти в главное меню." << endl;
        cout << "Введите команду: ";

        char input;
        cin >> input;

        playing = HandlePlayerInput(input, player, maze);
    }
}

void RunApplication()
{
    bool running = true;

    while (running)
    {
        ClearScreen();
        cout << "============================================" << endl;
        cout << "        ИГРА \"КУБИЧЕСКИЙ ЛАБИРИНТ\"" << endl;
        cout << "============================================" << endl;
        cout << "1 - Начать новую игру" << endl;
        cout << "2 - Загрузить сохранение и продолжить" << endl;
        cout << "3 - Выйти из приложения" << endl;
        cout << "Выберите пункт меню: ";

        int choice = 0;
        if (!(cin >> choice))
        {
            // если ввели не число — очищаем поток и повторяем цикл
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            RunGameSession(false);
            break;
        case 2:
            RunGameSession(true);
            break;
        case 3:
            running = false;
            cout << "Спасибо за игру! До встречи." << endl;
            break;
        default:
            cout << "Некорректный пункт меню. Попробуйте снова." << endl;
            break;
        }
    }
}
