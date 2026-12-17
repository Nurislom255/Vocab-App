#include <iostream>
#include <array>
#include <vector>
#include "json.hpp"
#include "file_ops.h"
#include "search.h"
#include "games.h"
#include "subjects.h"
using json = nlohmann::json;

const std::string divider(50, '#');
extern const std::string tild = " > ";
// Paths are resolved relative to the executable, so the app works no matter
// which directory it is launched from (e.g. `./main` or `./src/main`).
const std::string DATA_PATH = executableDir() + "/../data/all_words.json";
extern const std::string SAVED_DATA_PATH = executableDir() + "/saved.json";
extern const std::string SAVED_DATA_FILENAME = "saved.json";
const json ALL_WORDS = parseJSONFile(DATA_PATH);
json user_data = withDefaultUserData(parseJSONFile(SAVED_DATA_PATH));

void showMenu(const json& allWords);

int main () {
    srand(time(NULL));
    showMenu(ALL_WORDS);
    return 0;
}

void showMenu(const json& allWords) {
    std::string input;
    do {
        std::system("clear");
        std::cout << divider << '\n';
        std::cout << "VOCAB APP for Computer Science Students\n";
        std::cout << "   1. Search a word\n";
        std::cout << "   2. Play Games\n";
        std::cout << "   3. Learn Subject Specific Words\n";
        std::cout << "   0. Exit\n";
        std::cout << ::tild;
        std::cin >> input;
        if (input == "1") showSearch(allWords);
        else if (input == "2") showGames(allWords);
        else if (input == "3") showSubjects(allWords);
    } while (input != "0");
}