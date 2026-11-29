#include "search.h"
#include "file_ops.h"
extern std::string tild;
void showSearch(const json& allWords) {
    std::string input;
    char showSimilar = false;
    std::system("clear");
    std::cout << "Terminal cleared\n";
    while(true) {
        std::cout << "Enter a word to search (0 to go back)\n";
        std::cout << ::tild;
        std::cin >> input;
        if (input == "0" || input == "\n") break;
        std::cout << "Do you want to see similar results in addition to exact matches (y/n): ";
        std::cin >> showSimilar;
        switch (showSimilar) {
            case 'y': searchWord(allWords, input, 10, true); break;
            case 'n': 
            default: 
                searchWord(allWords, input, 10, false); break;
        }
    };
}

void searchWord(const json& allWords, const std::string input, const int limit, const bool showSimilar) {
    std::unordered_map<std::string, std::vector<std::string>> entries = {
        {"matches", {}},
        {"similar", {}}
    };
    std::string divider(50, '-');
    std::cout << divider << '\n';
    int count = 1;
    for (const auto& [uuid, word] : allWords.items()) {
        if (count > limit) break;
        if (word["word"] == input) {
            entries["matches"].push_back(uuid);
            count++;
        }
        else if (word["word"].get<std::string>().find(input) != std::string::npos) {
            entries["similar"].push_back(uuid);
            count++;
        }
    }
    if (entries["matches"].size() > 0 || entries["similar"].size() > 0) {
        if (entries["matches"].size() > 0) {
            saveSearchHistory(entries["matches"]);
            for (const auto& uuid : entries["matches"]) { // Printing exact match words
                std::cout << "Word: " << allWords[uuid]["word"] << " - ";
                std::cout << allWords[uuid]["pos"].get<std::string>() << " - ";
                std::cout << allWords[uuid]["level"].get<std::string>() << "\n";
                for (const auto& item : allWords[uuid]["definitions"]) {
                    std::cout << "   - " << item.get<std::string>() << '\n';
                }
            }
        }
        if (entries["similar"].size() > 0) {
            saveSearchHistory(entries["similar"]);
            if (entries["matches"].size() > 0 && entries["similar"].size() > 0 && showSimilar) {
                std::cout << "Similar words to " << input << ":\n";
            } else if (entries["similar"].size() > 0) {
                std::cout << "We could not find exact matches, but found some similar words:\n";
            }
            for (const auto& uuid : entries["similar"]) { // Printing similar words
                std::cout << "Word: " << allWords[uuid]["word"] << " - ";
                std::cout << allWords[uuid]["pos"].get<std::string>() << " - ";
                std::cout << allWords[uuid]["level"].get<std::string>() << '\n';
                for (const auto& item : allWords[uuid]["definitions"]) {
                    std::cout << "   - " << item.get<std::string>() << '\n';
                }
            }
        }
    } else {
        std::cout << "No matches or similar words found. Try searching another word\n";
    }
}