#include "Dictionary.h"
#include "DictionaryManager.h"
#include <doctest/doctest.h>
#include <fstream>
#include <stdexcept>

TEST_CASE("Dictionary::addWord - valid word") {
  Dictionary dict;
  Word word{"привет", {"hello", "hi"}};
  CHECK_NOTHROW(dict.addWord(word));
  CHECK(dict.size() == 1);
}

TEST_CASE("Dictionary::addWord - duplicate word throws exception") {
  Dictionary dict;
  Word word1{"привет", {"hello"}};
  Word word2{"привет", {"hi"}};
  dict.addWord(word1);
  CHECK_THROWS_AS(dict.addWord(word2), std::invalid_argument);
}

TEST_CASE("Dictionary::addWord - non-Cyrillic word throws exception") {
  Dictionary dict;
  Word word{"hello", {"world"}};
  CHECK_THROWS_AS(dict.addWord(word), std::invalid_argument);
}

TEST_CASE("Dictionary::removeWord - existing word") {
  Dictionary dict;
  Word word{"привет", {"hello"}};
  dict.addWord(word);
  CHECK_NOTHROW(dict.removeWord("привет"));
  CHECK(dict.size() == 0);
}

TEST_CASE("Dictionary::removeWord - non-existing word throws exception") {
  Dictionary dict;
  CHECK_THROWS_AS(dict.removeWord("привет"), std::runtime_error);
}

TEST_CASE("Dictionary::getRandomWord - non-empty dictionary") {
  Dictionary dict;
  dict.addWord({"привет", {"hello"}});
  dict.addWord({"мир", {"world"}});
  CHECK_NOTHROW(dict.getRandomWord());
}

TEST_CASE("Dictionary::getRandomWord - empty dictionary throws exception") {
  Dictionary dict;
  CHECK_THROWS_AS(dict.getRandomWord(), std::runtime_error);
}

TEST_CASE("Dictionary::isEmpty and size") {
  Dictionary dict;
  CHECK(dict.isEmpty() == true);
  CHECK(dict.size() == 0);

  dict.addWord({"привет", {"hello"}});
  CHECK(dict.isEmpty() == false);
  CHECK(dict.size() == 1);
}

TEST_CASE("DictionaryManager::loadFromFile - valid JSON") {
  std::ofstream tempFile("temp_dict.json");
  tempFile << R"({
        "words": [
            {"ru": "привет", "en": ["hello", "hi"]},
            {"ru": "мир", "en": ["world"]}
        ]
    })";
  tempFile.close();

  Dictionary dict;
  CHECK_NOTHROW(dict = DictionaryManager::loadFromFile("temp_dict.json"));
  CHECK(dict.size() == 2);

  std::remove("temp_dict.json");
}

TEST_CASE(
    "DictionaryManager::loadFromFile - non-existing file throws exception") {
  CHECK_THROWS_AS(DictionaryManager::loadFromFile("nonexistent.json"),
                  std::runtime_error);
}

TEST_CASE("DictionaryManager::saveToFile and loadFromFile") {
  Dictionary dict1;
  dict1.addWord({"привет", {"hello"}});
  dict1.addWord({"мир", {"world"}});

  DictionaryManager::saveToFile(dict1, "temp_save.json");

  Dictionary dict2 = DictionaryManager::loadFromFile("temp_save.json");
  CHECK(dict2.size() == 2);

  std::remove("temp_save.json");
}