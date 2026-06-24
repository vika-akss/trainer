#pragma once

#include <stdexcept>
#include <string>
#include <vector>

/**
 * @brief Структура для хранения одного слова с переводами
 */
struct Word {
  std::string ru;              ///< Русское слово (должно быть кириллицей)
  std::vector<std::string> en; ///< Список английских переводов
};

/**
 * @brief Класс для хранения и управления словарём слов
 */
class Dictionary {
public:
  /**
   * @brief Добавляет слово в словарь
   * @param word Слово для добавления
   * @throws std::invalid_argument если слово уже существует или невалидно
   */
  void addWord(const Word &word);

  /**
   * @brief Удаляет слово из словаря по русскому слову
   * @param ruWord Русское слово для удаления
   * @throws std::runtime_error если слово не найдено
   */
  void removeWord(const std::string &ruWord);

  /**
   * @brief Получает все слова из словаря
   * @return Вектор всех слов в словаре
   */
  std::vector<Word> getWords() const;

  /**
   * @brief Получает случайное слово из словаря
   * @return Случайное слово
   * @throws std::runtime_error если словарь пуст
   */
  Word getRandomWord() const;

  /**
   * @brief Проверяет, пуст ли словарь
   * @return true если словарь пуст, false иначе
   */
  bool isEmpty() const;

  /**
   * @brief Получает количество слов в словаре
   * @return Количество слов
   */
  size_t size() const;

  /**
   * @brief Валидирует все слова в словаре
   * @throws std::invalid_argument если найдено невалидное слово
   */
  void validate() const;

private:
  std::vector<Word> words; ///< Вектор слов в словаре

  /**
   * @brief Проверяет, существует ли слово в словаре
   * @param ruWord Русское слово для проверки
   * @return true если слово существует, false иначе
   */
  bool wordExists(const std::string &ruWord) const;
};