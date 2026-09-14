#include "Dictionary.h"
#include "StringUtils.h"
#include <algorithm>
#include <chrono>
#include <random>

void Dictionary::addWord(const Word &word) {
  if (word.ru.empty()) {
    throw std::invalid_argument("Russian word cannot be empty");
  }

  if (!StringUtils::isValidCyrillic(word.ru)) {
    throw std::invalid_argument("Russian word must be in Cyrillic: " + word.ru);
  }

  if (word.en.empty()) {
    throw std::invalid_argument("Word must have at least one translation: " +
                                word.ru);
  }

  if (wordExists(word.ru)) {
    throw std::invalid_argument("Word already exists in dictionary: " +
                                word.ru);
  }

  words.push_back(word);
}

void Dictionary::removeWord(const std::string &ruWord) {
  auto it = std::find_if(words.begin(), words.end(),
                         [&ruWord](const Word &w) { return w.ru == ruWord; });

  if (it == words.end()) {
    throw std::runtime_error("Word not found in dictionary: " + ruWord);
  }

  words.erase(it);
}

std::vector<Word> Dictionary::getWords() const { return words; }

Word Dictionary::getRandomWord() const {
  if (words.empty()) {
    throw std::runtime_error("Dictionary is empty");
  }

  unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
  std::mt19937 generator(seed); //генератор Мерсенна Твистера (алгоритм с хорошим качеством случайности)
  std::uniform_int_distribution<size_t> distribution(0, words.size() - 1);

  size_t randomIndex = distribution(generator);
  return words[randomIndex];
}

bool Dictionary::isEmpty() const { return words.empty(); }

size_t Dictionary::size() const { return words.size(); }

void Dictionary::validate() const {
  for (const auto &word : words) {
    if (word.ru.empty()) {
      throw std::invalid_argument("Found word with empty Russian translation");
    }

    if (!StringUtils::isValidCyrillic(word.ru)) {
      throw std::invalid_argument("Russian word must be in Cyrillic: " +
                                  word.ru);
    }

    if (word.en.empty()) {
      throw std::invalid_argument("Word must have at least one translation: " +
                                  word.ru);
    }
  }
}

bool Dictionary::wordExists(const std::string &ruWord) const {
  return std::any_of(words.begin(), words.end(),
                     [&ruWord](const Word &w) { return w.ru == ruWord; });
}