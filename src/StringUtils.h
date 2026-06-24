#pragma once

#include <string>
#include <vector>

/**
 * @brief Класс для работы со строками: валидация, сравнение, подсветка ошибок
 */
class StringUtils {
public:
  /**
   * @brief Проверяет, состоит ли строка только из кириллических символов
   * @param text Проверяемая строка в кодировке UTF-8
   * @return true если строка содержит только кириллицу и пробелы, false иначе
   * @throws std::invalid_argument если строка пустая
   */
  static bool isValidCyrillic(const std::string &text);

  /**
   * @brief Вычисляет расстояние Левенштейна между двумя строками
   * @param s1 Первая строка
   * @param s2 Вторая строка
   * @return Минимальное количество операций (вставка, удаление, замена)
   *         для превращения s1 в s2
   */
  static int calculateEditDistance(const std::string &s1,
                                   const std::string &s2);

  /**
   * @brief Подсвечивает различия между строками с помощью ANSI escape кодов
   * @param expected Ожидаемая строка (правильный ответ)
   * @param actual Введённая пользователем строка
   * @return Строка с ANSI escape кодами для подсветки ошибок красным цветом
   */
  static std::string highlightErrors(const std::string &expected,
                                     const std::string &actual);

private:
  /**
   * @brief Преобразует UTF-8 строку в вектор Unicode символов
   * @param utf8String Строка в кодировке UTF-8
   * @return Вектор кодов Unicode символов
   */
  static std::vector<int> utf8ToCodepoints(const std::string &utf8String);

  /**
   * @brief Преобразует вектор Unicode символов обратно в UTF-8 строку
   * @param codepoints Вектор кодов Unicode символов
   * @return Строка в кодировке UTF-8
   */
  static std::string codepointsToUtf8(const std::vector<int> &codepoints);
};