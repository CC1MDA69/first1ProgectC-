#include <fstream>
#include <iostream>
#include "FileManager.h"

using namespace std;

bool SaveProgress(const Player& player, const string& fileName)
{
    ofstream outFile(fileName);

    if (!outFile.is_open())
    {
        cout << "Не удалось открыть файл для сохранения: " << fileName << endl;
        return false;
    }

    // сохраняем три числа в строку: этаж, координата X, координата Y
    outFile << player.currentLevel << " " << player.x << " " << player.y << endl;

    outFile.close();
    cout << "Прогресс успешно сохранён в файл \"" << fileName << "\"." << endl;
    return true;
}

bool LoadProgress(Player& player, const string& fileName)
{
    ifstream inFile(fileName);

    if (!inFile.is_open())
    {
        cout << "Файл сохранения \"" << fileName << "\" не найден." << endl;
        return false;
    }

    int level, x, y;
    if (!(inFile >> level >> x >> y))
    {
        cout << "Файл сохранения повреждён или имеет неверный формат." << endl;
        inFile.close();
        return false;
    }

    inFile.close();

    // простая проверка корректности загруженных данных
    if (level < 0 || level >= LEVEL_COUNT || x < 0 || x >= MAZE_WIDTH || y < 0 || y >= MAZE_HEIGHT)
    {
        cout << "Файл сохранения содержит некорректные данные." << endl;
        return false;
    }

    player.currentLevel = level;
    player.x = x;
    player.y = y;

    cout << "Прогресс успешно загружен из файла \"" << fileName << "\"." << endl;
    return true;
}
