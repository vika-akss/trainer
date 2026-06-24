#include "Trainer.h"
#include "DictionaryManager.h"
#include "StringUtils.h"
#include <algorithm>
#include <fstream>
#include <chrono>
#include <random>
#include <iostream>

Trainer::Trainer(const Dictionary& dictionary, const std::string& mistakesFile)
    : dictionary(dictionary), mistakesFilePath(mistakesFile) {
    loadMistakes();
}

Word Trainer::getNextWord() {
    auto mistakeWords = mistakesDictionary.getWords();
    std::vector<Word> availableMistakes;

    for (const auto& word : mistakeWords) {
        if (usedInSession.find(word.ru) == usedInSession.end()) {
            availableMistakes.push_back(word);
        }
    }

    if (!availableMistakes.empty()) {
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator(seed);
        std::uniform_int_distribution<size_t> distribution(0, availableMistakes.size() - 1);

        size_t randomIndex = distribution(generator);
        Word selected = availableMistakes[randomIndex];
        usedInSession.insert(selected.ru);
        return selected;
    }

    auto words = dictionary.getWords();
    std::vector<Word> available;

    for (const auto& word : words) {
        if (usedInSession.find(word.ru) == usedInSession.end()) {
            available.push_back(word);
        }
    }

    if (!available.empty()) {
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator(seed);
        std::uniform_int_distribution<size_t> distribution(0, available.size() - 1);

        size_t randomIndex = distribution(generator);
        Word selected = available[randomIndex];
        usedInSession.insert(selected.ru);
        return selected;
    }

    throw std::runtime_error("No words available for training");
}

bool Trainer::checkAnswer(const Word& word, const std::string& userAnswer) {
    std::string normalizedAnswer = userAnswer;
    std::transform(normalizedAnswer.begin(), normalizedAnswer.end(),
                   normalizedAnswer.begin(), ::tolower);

    for (const auto& translation : word.en) {
        std::string normalizedTranslation = translation;
        std::transform(normalizedTranslation.begin(), normalizedTranslation.end(),
                       normalizedTranslation.begin(), ::tolower);

        if (normalizedAnswer == normalizedTranslation) {
            if (isInMistakes(word.ru)) {
                removeMistake(word.ru);
                saveMistakes();
            }
            return true;
        }
    }

    int minDistance = 1000;
    for (const auto& translation : word.en) {
        int distance = StringUtils::calculateEditDistance(translation, userAnswer);
        minDistance = std::min(minDistance, distance);
    }

    if (minDistance <= 1) {
        if (!isInMistakes(word.ru)) {
            addMistake(word);
            saveMistakes();
        }
        return false;
    }

    if (!isInMistakes(word.ru)) {
        addMistake(word);
        saveMistakes();
    }
    return false;
}

void Trainer::loadMistakes() {
    try {
        mistakesDictionary = DictionaryManager::loadFromFile(mistakesFilePath);
    } catch (const std::exception& e) {
        mistakesDictionary = Dictionary();
    }
}

void Trainer::saveMistakes() {
    if (mistakesDictionary.isEmpty()) {
        std::remove(mistakesFilePath.c_str());
    } else {
        DictionaryManager::saveToFile(mistakesDictionary, mistakesFilePath);
    }
}

size_t Trainer::getMistakesCount() const {
    return mistakesDictionary.size();
}

bool Trainer::hasWords() const {
    return !dictionary.isEmpty() || !mistakesDictionary.isEmpty();
}

void Trainer::addMistake(const Word& word) {
    try {
        mistakesDictionary.addWord(word);
    } catch (const std::exception& e) {
    }
}

void Trainer::removeMistake(const std::string& ruWord) {
    try {
        mistakesDictionary.removeWord(ruWord);
    } catch (const std::exception& e) {
    }
}

bool Trainer::isInMistakes(const std::string& ruWord) const {
    auto words = mistakesDictionary.getWords();
    return std::any_of(words.begin(), words.end(),
        [&ruWord](const Word& w) { return w.ru == ruWord; });
}