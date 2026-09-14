#include "StringUtils.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

const std::string RED_COLOR = "\033[31m";
const std::string RESET_COLOR = "\033[0m";

bool StringUtils::isValidCyrillic(const std::string &text) {
  if (text.empty()) {
    throw std::invalid_argument("String cannot be empty");
  }

  std::vector<int> codepoints = utf8ToCodepoints(text);

  for (int codepoint : codepoints) {
    bool isCyrillic = (codepoint >= 0x0400 && codepoint <= 0x04FF);
    bool isSpace = (codepoint == 0x0020);

    if (!isCyrillic && !isSpace) {
      return false;
    }
  }

  return true;
}

// Начало реализации алгоритма Левенштейна (расстояние редактирования).
// Идея алгоритма описана в учебниках по алгоритмам, например:
// - Кормен Т. и др. "Алгоритмы: построение и анализ", глава о динамическом
// программировании
// - https://en.wikipedia.org/wiki/Levenshtein_distance
// Реализация выполнена с использованием классического метода
// динамического программирования с матрицей dp[i][j].
int StringUtils::calculateEditDistance(const std::string &s1,
                                       const std::string &s2) {
  std::vector<int> cp1 = utf8ToCodepoints(s1);
  std::vector<int> cp2 = utf8ToCodepoints(s2);

  int m = cp1.size();
  int n = cp2.size();

  // Создаём матрицу для динамического программирования
  // dp[i][j] = расстояние Левенштейна между первыми i символами s1 и первыми j
  // символами s2
  std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));

  // Базовые случаи: расстояние от пустой строки до строки длиной i равно i
  for (int i = 0; i <= m; i++) {
    dp[i][0] = i;
  }
  for (int j = 0; j <= n; j++) {
    dp[0][j] = j;
  }

  // Заполняем матрицу
  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      if (cp1[i - 1] == cp2[j - 1]) {
        // Символы совпадают — ничего не делаем
        dp[i][j] = dp[i - 1][j - 1];
      } else {
        // Символы разные — выбираем минимальную операцию
        dp[i][j] = 1 + std::min({
                           dp[i - 1][j],    // удаление
                           dp[i][j - 1],    // вставка
                           dp[i - 1][j - 1] // замена
                       });
      }
    }
  }

  return dp[m][n];
}
// Конец реализации алгоритма Левенштейна.

std::string StringUtils::highlightErrors(const std::string &expected,
                                         const std::string &actual) {
  int distance = calculateEditDistance(expected, actual);

  if (distance > 1) {
    return RED_COLOR + expected + RESET_COLOR;
  }

  if (distance == 0) {
    return expected;
  }

  std::vector<int> cpExpected = utf8ToCodepoints(expected);
  std::vector<int> cpActual = utf8ToCodepoints(actual);

  int m = cpExpected.size();
  int n = cpActual.size();

  std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));

  for (int i = 0; i <= m; i++) {
    dp[i][0] = i;
  }
  for (int j = 0; j <= n; j++) {
    dp[0][j] = j;
  }

  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      if (cpExpected[i - 1] == cpActual[j - 1]) {
        dp[i][j] = dp[i - 1][j - 1];
      } else {
        dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
      }
    }
  }

  std::string result;
  int i = m, j = n;

  std::vector<std::pair<std::string, bool>> aligned;

  while (i > 0 || j > 0) {
    if (i > 0 && j > 0 && cpExpected[i - 1] == cpActual[j - 1]) {
      aligned.push_back({codepointsToUtf8({cpExpected[i - 1]}), false});
      i--;
      j--;
    } else if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + 1) {
      aligned.push_back({codepointsToUtf8({cpExpected[i - 1]}), true});
      i--;
      j--;
    } else if (i > 0 && dp[i][j] == dp[i - 1][j] + 1) {
      aligned.push_back({codepointsToUtf8({cpExpected[i - 1]}), true});
      i--;
    } else if (j > 0 && dp[i][j] == dp[i][j - 1] + 1) {
      aligned.push_back({codepointsToUtf8({cpActual[j - 1]}), true});
      j--;
    } else {
      if (i > 0) {
        aligned.push_back({codepointsToUtf8({cpExpected[i - 1]}), true});
        i--;
      }
      if (j > 0) {
        aligned.push_back({codepointsToUtf8({cpActual[j - 1]}), true});
        j--;
      }
    }
  }

  std::reverse(aligned.begin(), aligned.end());

  bool inRed = false;
  for (const auto &[ch, highlight] : aligned) {
    if (highlight && !inRed) {
      result += RED_COLOR;
      inRed = true;
    } else if (!highlight && inRed) {
      result += RESET_COLOR;
      inRed = false;
    }
    result += ch;
  }

  if (inRed) {
    result += RESET_COLOR;
  }

  return result;
}

// Заимствование: Алгоритм кодирования и декодирования UTF-8.
// Начало реализации декодирования UTF-8.
// Формат UTF-8 описан в стандарте RFC 3629, а также в общедоступных материалах.
std::vector<int> StringUtils::utf8ToCodepoints(const std::string &utf8String) {
  std::vector<int> codepoints;
  size_t i = 0;

  while (i < utf8String.size()) {
    unsigned char byte = utf8String[i];

    int codepoint;
    int bytesToRead;

    // Определяем количество байт в символе по первому байту
    if ((byte & 0x80) == 0) {
      // 0xxxxxxx — 1 байт (ASCII)
      codepoint = byte;
      bytesToRead = 1;
    } else if ((byte & 0xE0) == 0xC0) {
      // 110xxxxx — 2 байта (кириллица и другие)
      codepoint = byte & 0x1F;
      bytesToRead = 2;
    } else if ((byte & 0xF0) == 0xE0) {
      // 1110xxxx — 3 байта
      codepoint = byte & 0x0F;
      bytesToRead = 3;
    } else {
      // 11110xxx — 4 байта
      codepoint = byte & 0x07;
      bytesToRead = 4;
    }

    // Читаем остальные байты
    for (int j = 1; j < bytesToRead && i + j < utf8String.size(); j++) {
      codepoint = (codepoint << 6) | (utf8String[i + j] & 0x3F);
    }

    codepoints.push_back(codepoint);
    i += bytesToRead;
  }

  return codepoints;
}
// Конец реализации декодирования UTF-8.

// Начало реализации кодирования в UTF-8.
// Формат описан в стандарте RFC 3629.
std::string StringUtils::codepointsToUtf8(const std::vector<int> &codepoints) {
  std::string result;

  for (int codepoint : codepoints) {
    if (codepoint < 0x80) {
      // 1 байт
      result += static_cast<char>(codepoint);
    } else if (codepoint < 0x800) {
      // 2 байта
      result += static_cast<char>(0xC0 | (codepoint >> 6));
      result += static_cast<char>(0x80 | (codepoint & 0x3F));
    } else if (codepoint < 0x10000) {
      // 3 байта
      result += static_cast<char>(0xE0 | (codepoint >> 12));
      result += static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
      result += static_cast<char>(0x80 | (codepoint & 0x3F));
    } else {
      // 4 байта
      result += static_cast<char>(0xF0 | (codepoint >> 18));
      result += static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F));
      result += static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
      result += static_cast<char>(0x80 | (codepoint & 0x3F));
    }
  }

  return result;
}
// Конец реализации кодирования в UTF-8.