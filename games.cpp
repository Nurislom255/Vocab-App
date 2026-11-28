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
        std::cout << "   0. Exit\n";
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
    json empty;
    std::unordered_map<std::string, json> topics;
    for (const auto& [uuid, word] : allWords.items()) {
        if (word["topic"].is_null()) {
            topics["null"].push_back(word);
        } else {
            topics[word["topic"]].push_back(word);
        }
    }
    int input;
    while (true) {
        int count = 0;
        std::vector<std::string> topicsArr;
        std::system("clear");
        std::cout << "Select a topic to continue (-1 to skip):\n";
        for (const auto& [topic, b] : topics) {
            std::cout << "   " << count+1 << ". " << topic << '\n';
            topicsArr.push_back(topic);
            count++;
        }
        std::cout << "   0. Go back\n";
        if (!(std::cin >> input)) {
            std::cin.clear();
            std::cin.ignore(100, '\n');
            continue;
        }
        if (input < -1 || input > topics.size()) continue;
        else if (input == 0) return empty;
        else if (input == -1) return topics["null"];
        else return topics[topicsArr[input-1]];
    }
}

void playMultipleChoice(const json& words) {
    std::vector<Question> quiz;
    std::vector<std::string> correctUUIDs, allUUIDs;
    if (words.size() > 10) {
        for (const auto& [uuid, word] : words.items()) {
            allUUIDs.push_back(uuid);
        }
        for (int i = 0; i < 10; i++) {
            int r = rand();
            std::string questionUUID = allUUIDs[r];
            bool unique = std::find(correctUUIDs.begin(), correctUUIDs.end(), allUUIDs[r]) == std::end(correctUUIDs);
            if (unique) {
                correctUUIDs.push_back(questionUUID);
                quiz[i].correcctUUID = questionUUID;
            } else i--;
        }
    } else std::cout << "Cannot play this game because databse is no large enough\n";

}
void playMultiplayer(const json& words) {
    
}
void playMatchingWords(const json& words) {
    
}