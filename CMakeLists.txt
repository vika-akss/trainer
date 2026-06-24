cmake_minimum_required(VERSION 3.14)
project(trainer LANGUAGES CXX)

# Указываем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем автоматическую сборку тестов через ctest
enable_testing()

# --- Подключаем библиотеку nlohmann/json через FetchContent ---
include(FetchContent)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

# --- Подключаем Doctest для тестов ---
FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.4.11
)
FetchContent_MakeAvailable(doctest)

add_executable(trainer
    src/main.cpp
    src/StringUtils.cpp
    src/Dictionary.cpp
    src/DictionaryManager.cpp
    src/Trainer.cpp
)

target_include_directories(trainer PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(trainer PRIVATE nlohmann_json::nlohmann_json)

add_executable(trainer_tests
    tests/test_main.cpp
    tests/test_string_utils.cpp
    tests/test_dictionary.cpp
    tests/test_trainer.cpp
    src/StringUtils.cpp
    src/Dictionary.cpp
    src/DictionaryManager.cpp
    src/Trainer.cpp
)

target_include_directories(trainer_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(trainer_tests PRIVATE nlohmann_json::nlohmann_json doctest::doctest)

include(${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake)
doctest_discover_tests(trainer_tests)