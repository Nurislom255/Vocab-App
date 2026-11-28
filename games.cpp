#include "games.h"
#include "types.h"

void showGames (const json& allWords) {
    int input;
    do {
        std::system("clear");
        std::cout << "Select which game you want to play:\n";
        std::cout << "   1. Multiple Choice\n";
        std::cout << "   2. Multiplayer (against bots)\n";
        std::cout << "   3. Matching Words\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
        switch (input) {
            case 1:
                playMultipleChoice(chooseTopic(allWords));
                break;
            case 2:
                playMultiplayer(chooseTopic(allWords));
                break;
            case 3:
                playMatchingWords(chooseTopic(allWords));
                break;
            case 0:
                return;
        }
    } while (input != 0);
}

json chooseTopic(const json& allWords) {
    json words;
    std::string currentTopic;
    std::vector<std::string> topics;
    for (const auto& [uuid, word] : allWords.items()) {
        if (!word["topic"].is_null() && std::find(topics.begin(), topics.end(), word["topic"].get<std::string>()) == topics.end()) {
            topics.push_back(word["topic"]);
        }
    }
    // Displaying topic selection until user exits:
    std::string input;
    do {
        std::system("clear");
        std::cout << "Select a topic to continue:\n";
        for (int i = 0; i < topics.size(); i++) {
            std::cout << "   " << i+1 << ". " << topics[i] << "\n";
        }
        std::cout << "   " << topics.size()+1 << ". Select all\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
        if (std::stoi(input) < 0 || std::stoi(input) > topics.size()+1) continue;
        else if (std::stoi(input) > 0 && std::stoi(input) < topics.size()+1) {
            currentTopic = topics[std::stoi(input)-1];
        } else currentTopic = "";
        words = selectWords(allWords, currentTopic);
    } while (input != "0");
    return words;
}

void playMultipleChoice(const json& words) {

}
void playMultiplayer(const json& words) {
    
}
void playMatchingWords(const json& words) {
    
}
json selectWords(const json& allWords, const std::string currentTopic) {
    json words;
    if (currentTopic == "") {
        return allWords;
    } else {
        for (const auto& [uuid, word] : allWords.items()) {
            if (!word["topic"].is_null() && word["topic"] == currentTopic) {
                words[uuid] = word;
            }
        }
    }
    return words;
}