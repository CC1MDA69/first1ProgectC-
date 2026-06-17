#pragma once

#include <string>
#include "Player.h"

// Сохраняет текущий прогресс игрока (этаж и координаты) в текстовый файл
bool SaveProgress(const Player& player, const std::string& fileName);

// Загружает прогресс игрока из текстового файла.
// Возвращает true, если загрузка прошла успешно.
bool LoadProgress(Player& player, const std::string& fileName);
