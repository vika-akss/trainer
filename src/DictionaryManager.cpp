#include "DictionaryManager.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

Dictionary DictionaryManager::loadFromFile(const std::string &filePath) {
  std::ifstream file(filePath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open file: " + filePath);
  }

  json jsonData;
  try {
    file >> jsonData;
  } catch (const json::parse_error &e) {
    throw std::runtime_error("Invalid JSON format in file: " + filePath);
  }

  Dictionary dict;

  if (!jsonData.contains("words") || !jsonData["words"].is_array()) {
    throw std::runtime_error("JSON must contain 'words' array");
  }

  for (const auto &wordJson : jsonData["words"]) {
    if (!wordJson.contains("ru") || !wordJson.contains("en")) {
      throw std::runtime_error("Each word must have 'ru' and 'en' fields");
    }

    Word word;
    word.ru = wordJson["ru"].get<std::string>();

    if (wordJson["en"].is_array()) {
      for (const auto &translation : wordJson["en"]) {
        word.en.push_back(translation.get<std::string>());
      }
    } else {
      word.en.push_back(wordJson["en"].get<std::string>());
    }

    dict.addWord(word);
  }

  dict.validate();
  return dict;
}

void DictionaryManager::saveToFile(const Dictionary &dictionary,
                                   const std::string &filePath) {
  json jsonData;
  jsonData["words"] = json::array();

  for (const auto &word : dictionary.getWords()) {
    json wordJson;
    wordJson["ru"] = word.ru;
    wordJson["en"] = word.en;
    jsonData["words"].push_back(wordJson);
  }

  std::ofstream file(filePath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot write to file: " + filePath);
  }

  file << jsonData.dump(2);
}