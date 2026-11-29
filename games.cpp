#include "games.h"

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
    std::string currentTopic = "all";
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
        } else currentTopic = "all";
        return words = selectWords(allWords, currentTopic);
    } while (input != "0");
    return words;
}

void playMultipleChoice(const json& words) {
    std::string input;
    while (true) {
        if (words.size() < 10) {
            std::cout << "Not enough words available to play this game\n";
            std::cout << "Do you want to go back (ha or yes or да): ";
            std::cin >> input;
            if (input == "ha" || input == "yes" || input == "да") break;
            else continue;
        } else {
            // Actual game
        }
    }
}
void playMultiplayer(const json& words) {
    
}
void playMatchingWords(const json& words) {
    
}
json selectWords(const json& allWords, const std::string currentTopic) {
    json words;
    if (currentTopic == "all") {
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

std::vector<Question> selectQuestions(const json& words, int count, int optionCount) { // i.e. 4 options vs 6 options
    std::vector<Question> quiz;
    if (words.size() >= count && words.size() > optionCount) {
        std::vector<std::string> allUUIDs;
        for (const auto& [uuid, word] : words.items()) {
            allUUIDs.push_back(uuid);
        }
        // Getting actual (random) questions
        std::vector<std::string> correctUUIDs;
        for (int i = 0; i < count; i++) {
            Question q;

            // Getting one correct question ID to start
            int r = rand() % allUUIDs.size();
            while (std::find(correctUUIDs.begin(), correctUUIDs.end(), allUUIDs[r]) != correctUUIDs.end()) { // Loop until current question id cannot be found withing previous word UUIDs
                r = rand() % allUUIDs.size();
            }
            correctUUIDs.push_back(allUUIDs[r]);
            q.correcctUUID = allUUIDs[r];
            q.uuids.push_back(allUUIDs[r]);

            // Getting Distractor questions
            for (int j = 0; j < optionCount-1; j++) { // for 4 optionCount, we get 3 distractors
                int rD = rand() % allUUIDs.size(); // random num for Distractor
                while (std::find(q.uuids.begin(), q.uuids.end(), allUUIDs[rD]) != q.uuids.end()) { // Loop until current distractor is not found within question UUIDs list
                    rD = rand() % allUUIDs.size();
                }
                q.uuids.push_back(allUUIDs[rD]);
            }
            // Shuffle questions + distractors
            for (int j = 0; j < q.uuids.size(); j++) {
                int r = rand() % q.uuids.size();
                std::string temp = q.uuids[j];
                q.uuids[j] = q.uuids[r];
                q.uuids[r] = temp;
            }
            quiz.push_back(q);
        }
    } else {
        std::cout << "Not enough words found for the game\n";
    }
    return quiz;
}