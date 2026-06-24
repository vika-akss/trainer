#include "DictionaryManager.h"
#include "StringUtils.h"
#include "Trainer.h"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

const std::string GREEN_COLOR = "\033[32m";
const std::string RED_COLOR = "\033[31m";
const std::string YELLOW_COLOR = "\033[33m";
const std::string RESET_COLOR = "\033[0m";

int main() {
  try {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::string dictPath = "dictionaries/basic.json";
    std::string mistakesPath = "errors/mistakes.json";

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