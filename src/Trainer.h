#pragma once

#include "Dictionary.h"
#include <set>
#include <string>
#include <vector>

/**
 * @brief Класс для управления процессом тренировки
 */
class Trainer {
public:
  /**
   * @brief Конструктор тренера
   * @param dictionary Словарь для тренировки
   * @param mistakesFile Путь к файлу с ошибочными словами
   */
  Trainer(const Dictionary &dictionary, const std::string &mistakesFile);

  /**
   * @brief Получает следующее слово для тренировки
   *
   * Сначала выбирает случайное слово из основного словаря,
   * которое ещё не было показано в текущей сессии.
   * Если все слова из основного словаря уже показаны,
   * берёт слово из списка ошибочных.
   * Слова не повторяются в рамках одной сессии.
   *
   * @return Слово для тренировки
   * @throws std::runtime_error если все слова уже были показаны
   */
  Word getNextWord();

  /**
   * @brief Проверяет ответ пользователя
   * @param word Слово, которое было показано
   * @param userAnswer Ответ пользователя
   * @return true если ответ правильный, false иначе
   */
  bool checkAnswer(const Word &word, const std::string &userAnswer);

  /**
   * @brief Загружает список ошибочных слов из файла
   */
  void loadMistakes();

  /**
   * @brief Сохраняет список ошибочных слов в файл
   */
  void saveMistakes();

  /**
   * @brief Получает количество ошибочных слов
   * @return Количество слов в списке ошибок
   */
  size_t getMistakesCount() const;

  /**
   * @brief Проверяет, есть ли слова для тренировки
   * @return true если есть слова, false иначе
   */
  bool hasWords() const;

private:
  Dictionary dictionary;         ///< Основной словарь
  Dictionary mistakesDictionary; ///< Словарь ошибочных слов
  std::string mistakesFilePath;  ///< Путь к файлу с ошибками
  std::set<std::string>
      usedInSession; ///< Слова, уже показанные в текущей сессии

  /**
   * @brief Добавляет слово в список ошибок
   * @param word Слово для добавления
   */
  void addMistake(const Word &word);

  /**
   * @brief Удаляет слово из списка ошибок
   * @param ruWord Русское слово для удаления
   */
  void removeMistake(const std::string &ruWord);

  /**
   * @brief Проверяет, есть ли слово в списке ошибок
   * @param ruWord Русское слово для проверки
   * @return true если слово в списке ошибок, false иначе
   */
  bool isInMistakes(const std::string &ruWord) const;
};