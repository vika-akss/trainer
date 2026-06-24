#pragma once

#include "Dictionary.h"
#include <string>

/**
 * @brief Класс для загрузки и сохранения словарей в JSON файлы
 */
class DictionaryManager {
public:
  /**
   * @brief Загружает словарь из JSON файла
   * @param filePath Путь к JSON файлу
   * @return Загруженный словарь
   * @throws std::runtime_error если файл не найден или невалиден
   */
  static Dictionary loadFromFile(const std::string &filePath);

  /**
   * @brief Сохраняет словарь в JSON файл
   * @param dictionary Словарь для сохранения
   * @param filePath Путь к JSON файлу
   * @throws std::runtime_error если не удалось записать файл
   */
  static void saveToFile(const Dictionary &dictionary,
                         const std::string &filePath);
};