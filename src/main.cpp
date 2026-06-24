#include "DictionaryManager.h"
#include "StringUtils.h"
#include "Trainer.h"
#include <iostream>
#include <map>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

const std::string GREEN_COLOR = "\033[32m";
const std::string RED_COLOR = "\033[31m";
const std::string YELLOW_COLOR = "\033[33m";
const std::string RESET_COLOR = "\033[0m";

/**
 * @brief Парсит аргументы командной строки
 * @param argc Количество аргументов
 * @param argv Массив аргументов
 * @return Карта аргументов (ключ -> значение)
 */
std::map<std::string, std::string> parseArguments(int argc, char *argv[]) {
  std::map<std::string, std::string> args;

  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    size_t equalPos = arg.find('=');

    if (equalPos != std::string::npos) {
      std::string key = arg.substr(0, equalPos);
      std::string value = arg.substr(equalPos + 1);
      args[key] = value;
    }
  }

  return args;
}

/**
 * @brief Показывает справку по использованию программы
 */
void showHelp() {
  std::cout << "Usage: trainer [options]\n";
  std::cout << "Options:\n";
  std::cout << "  --dict=<path>       Path to dictionary JSON file (default: "
               "dictionaries/basic.json)\n";
  std::cout << "  --mistakes=<path>   Path to mistakes JSON file (default: "
               "errors/mistakes.json)\n";
  std::cout << "  --help              Show this help message\n";
}

int main(int argc, char *argv[]) {
  try {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    auto args = parseArguments(argc, argv);

    if (args.find("--help") != args.end()) {
      showHelp();
      return 0;
    }

    std::string dictPath =
        args.count("--dict") ? args["--dict"] : "dictionaries/basic.json";
    std::string mistakesPath =
        args.count("--mistakes") ? args["--mistakes"] : "errors/mistakes.json";

    std::cout << "Loading dictionary from: " << dictPath << std::endl;
    Dictionary dictionary = DictionaryManager::loadFromFile(dictPath);
    std::cout << GREEN_COLOR << "Dictionary loaded successfully! "
              << dictionary.size() << " words." << RESET_COLOR << std::endl;

    Trainer trainer(dictionary, mistakesPath);

    if (trainer.getMistakesCount() > 0) {
      std::cout << YELLOW_COLOR << "You have " << trainer.getMistakesCount()
                << " words to review." << RESET_COLOR << std::endl;
    }

    std::cout << "\nStarting training session. Press Ctrl+C to exit.\n"
              << std::endl;

    while (trainer.hasWords()) {
      Word word = trainer.getNextWord();

      std::cout << "Translate: " << GREEN_COLOR << word.ru << RESET_COLOR
                << std::endl;
      std::cout << "Your answer: ";

      std::string userAnswer;
      std::getline(std::cin, userAnswer);

      if (userAnswer == "exit" || userAnswer == "quit") {
        std::cout << "\nExiting training session..." << std::endl;
        break;
      }

      bool isCorrect = trainer.checkAnswer(word, userAnswer);

      if (isCorrect) {
        std::cout << GREEN_COLOR << "✓ Correct!" << RESET_COLOR << std::endl;
      } else {
        std::cout << RED_COLOR << "✗ Incorrect!" << RESET_COLOR << std::endl;

        std::string highlighted =
            StringUtils::highlightErrors(word.en[0], userAnswer);
        std::cout << "Expected: " << highlighted << std::endl;
        std::cout << "Correct answer(s): ";
        for (size_t i = 0; i < word.en.size(); i++) {
          std::cout << word.en[i];
          if (i < word.en.size() - 1)
            std::cout << ", ";
        }
        std::cout << std::endl;
      }

      std::cout << std::endl;
    }

    std::cout << "\nTraining session completed!" << std::endl;
    return 0;

  } catch (const std::exception &e) {
    std::cerr << RED_COLOR << "Error: " << e.what() << RESET_COLOR << std::endl;
    return 1;
  }
}