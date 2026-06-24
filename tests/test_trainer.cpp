#include "Trainer.h"
#include <doctest/doctest.h>
#include <fstream>

TEST_CASE("Trainer::checkAnswer - correct answer") {
  Dictionary dict;
  dict.addWord({"привет", {"hello", "hi"}});
  Trainer trainer(dict, "temp_mistakes.json");

  Word word = {"привет", {"hello", "hi"}};
  CHECK(trainer.checkAnswer(word, "hello") == true);
  CHECK(trainer.checkAnswer(word, "hi") == true);
  CHECK(trainer.checkAnswer(word, "HELLO") == true);

  std::remove("temp_mistakes.json");
}

TEST_CASE("Trainer::checkAnswer - incorrect answer") {
  Dictionary dict;
  dict.addWord({"привет", {"hello"}});
  Trainer trainer(dict, "temp_mistakes.json");

  Word word = {"привет", {"hello"}};
  CHECK(trainer.checkAnswer(word, "world") == false);
  CHECK(trainer.getMistakesCount() == 1);

  std::remove("temp_mistakes.json");
}

TEST_CASE("Trainer::checkAnswer - removes from mistakes on correct answer") {
  Dictionary dict;
  dict.addWord({"привет", {"hello"}});
  Trainer trainer(dict, "temp_mistakes.json");

  Word word = {"привет", {"hello"}};
  trainer.checkAnswer(word, "wrong"); 
  CHECK(trainer.getMistakesCount() == 1);

  trainer.checkAnswer(word, "hello"); 
  CHECK(trainer.getMistakesCount() == 0);

  std::remove("temp_mistakes.json");
}

TEST_CASE("Trainer::getNextWord - returns word from dictionary") {
  Dictionary dict;
  dict.addWord({"привет", {"hello"}});
  dict.addWord({"мир", {"world"}});
  Trainer trainer(dict, "temp_mistakes.json");

  CHECK_NOTHROW(trainer.getNextWord());

  std::remove("temp_mistakes.json");
}

TEST_CASE("Trainer::hasWords - non-empty dictionary") {
  Dictionary dict;
  dict.addWord({"привет", {"hello"}});
  Trainer trainer(dict, "temp_mistakes.json");

  CHECK(trainer.hasWords() == true);

  std::remove("temp_mistakes.json");
}

TEST_CASE("Trainer::hasWords - empty dictionary") {
  Dictionary dict;
  Trainer trainer(dict, "temp_mistakes.json");

  CHECK(trainer.hasWords() == false);

  std::remove("temp_mistakes.json");
}