#include "StringUtils.h"
#include <doctest/doctest.h>
#include <stdexcept>

TEST_CASE("StringUtils::isValidCyrillic - positive cases") {
  CHECK(StringUtils::isValidCyrillic("привет") == true);
  CHECK(StringUtils::isValidCyrillic("мир") == true);
  CHECK(StringUtils::isValidCyrillic("кот собака") == true);
  CHECK(StringUtils::isValidCyrillic("Ё") == true);
}

TEST_CASE("StringUtils::isValidCyrillic - negative cases") {
  CHECK(StringUtils::isValidCyrillic("hello") == false);
  CHECK(StringUtils::isValidCyrillic("привет123") == false);
  CHECK(StringUtils::isValidCyrillic("мир!") == false);
  CHECK(StringUtils::isValidCyrillic("cat") == false);
}

TEST_CASE("StringUtils::isValidCyrillic - empty string throws exception") {
  CHECK_THROWS_AS(StringUtils::isValidCyrillic(""), std::invalid_argument);
}

TEST_CASE("StringUtils::calculateEditDistance - identical strings") {
  CHECK(StringUtils::calculateEditDistance("кот", "кот") == 0);
  CHECK(StringUtils::calculateEditDistance("привет", "привет") == 0);
}

TEST_CASE("StringUtils::calculateEditDistance - one character difference") {
  CHECK(StringUtils::calculateEditDistance("кот", "котт") == 1);
  CHECK(StringUtils::calculateEditDistance("кот", "кто") == 2);
  CHECK(StringUtils::calculateEditDistance("кот", "код") == 1);
}

TEST_CASE("StringUtils::calculateEditDistance - completely different strings") {
  CHECK(StringUtils::calculateEditDistance("кот", "собака") == 5);
  CHECK(StringUtils::calculateEditDistance("", "привет") == 6);
  CHECK(StringUtils::calculateEditDistance("мир", "") == 3);
}

TEST_CASE("StringUtils::highlightErrors - no errors") {
  std::string result = StringUtils::highlightErrors("кот", "кот");
  CHECK(result == "кот");
}

TEST_CASE("StringUtils::highlightErrors - with errors") {
  std::string result = StringUtils::highlightErrors("кот", "котт");
  CHECK(result.find("\033[31m") != std::string::npos);
}