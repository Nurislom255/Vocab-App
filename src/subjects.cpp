#include "subjects.h"

const std::vector<std::string> SUBJECTS = {
    "Computer Programming",
    "Physics",
    "Calculus for Engineers",
    "Introduction to Computing, AI and Professional Ethics",
    "Discrete Mathematics",
    "Linear Algebra",
    "Object-Oriented Programming",
    "Data Structures and Algorithm Analysis",
    "Computer Organization and Architecture",
    "Probability and Statistics",
    "Database Systems",
    "SQL and Data Modelling",
    "Software Engineering",
    "Theory of Automata",
    "Machine Learning and Natural Language Processing"
};
const std::vector<std::string> FREE_SUBJECTS = {"Computer Programming", "Physics"};

void showSubjects(const json& allWords) {
    std::string input;
    do {
        std::system("clear");
        std::cout << "Learn Subject Specific Words   Coins: " << user_data["userStats"]["coins"].get<int>() << '\n';
        for (int i = 0; i < SUBJECTS.size(); i++) {
            std::cout << "   " << i+1 << ". " << SUBJECTS[i];
            if (isUnlocked(SUBJECTS[i])) {
                if (user_data["subjectHistory"].contains(SUBJECTS[i])) {
                    std::cout << " (learned " << user_data["subjectHistory"][SUBJECTS[i]]["learned"].get<int>() << ")";
                }
            } else {
                std::cout << " [locked - " << unlockPrice() << " coins]";
            }
            std::cout << '\n';
        }
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
        int choice = toNumber(input);
        if (choice < 1 || choice > SUBJECTS.size()) continue;

        const std::string& subject = SUBJECTS[choice-1];
        if (isUnlocked(subject)) {
            learnSubject(allWords, subject);
        } else {
            buySubject(subject);
        }
    } while (input != "0");
}

bool isUnlocked(const std::string& subject) {
    if (std::find(FREE_SUBJECTS.begin(), FREE_SUBJECTS.end(), subject) != FREE_SUBJECTS.end()) return true;
    for (const auto& item : user_data["userStats"]["unlocekdLibraries"]) {
        if (item == subject) return true;
    }
    return false;
}

// 10, 20, 30, 40, 50, then 60 max
int unlockPrice() {
    int price = 10 * (user_data["userStats"]["unlocekdLibraries"].size() + 1);
    if (price > 60) price = 60;
    return price;
}

void buySubject(const std::string& subject) {
    int price = unlockPrice();
    int coins = user_data["userStats"]["coins"].get<int>();
    if (coins < price) {
        std::cout << "You need " << price << " coins, you have " << coins << ". Play games to earn more!\n";
        waitForEnter();
        return;
    }
    std::string answer;
    std::cout << "Unlock " << subject << " for " << price << " coins? (y/n): ";
    std::cin >> answer;
    if (answer != "y") return;
    updateUserStats(user_data, -price);
    user_data["userStats"]["unlocekdLibraries"].push_back(subject);
    saveGameData(user_data, SAVED_DATA_PATH);
    std::cout << subject << " unlocked!\n";
    waitForEnter();
}

void learnSubject(const json& allWords, const std::string& subject) {
    json words = selectWords(allWords, subject);
    std::vector<std::string> uuids;
    for (const auto& [uuid, word] : words.items()) {
        uuids.push_back(uuid);
    }
    // Shuffle cards
    for (int i = 0; i < uuids.size(); i++) {
        int r = rand() % uuids.size();
        std::string temp = uuids[i];
        uuids[i] = uuids[r];
        uuids[r] = temp;
    }

    for (int i = 0; i < uuids.size(); i++) {
        const json& word = words[uuids[i]];
        std::system("clear");
        std::cout << subject << "   Card " << i+1 << "/" << uuids.size() << "\n\n";
        std::cout << word["word"].get<std::string>() << " - " << word["pos"].get<std::string>() << "\n\n";
        std::cout << "Press Enter to see the meaning...";
        std::cin.ignore(10000, '\n');
        std::cin.get();

        for (const auto& item : word["definitions"]) {
            std::cout << "   - " << item.get<std::string>() << '\n';
        }
        for (const auto& item : word["examples"]) {
            std::cout << "   e.g. " << item.get<std::string>() << '\n';
        }
        std::string answer;
        std::cout << "\nDid you know it? (y/n, 0 to stop): ";
        std::cin >> answer;
        if (answer == "0") break;
        updateWordStats(user_data, uuids[i], answer == "y");
    }

    updateSubjectHistory(user_data, subject, countLearned(words));
    saveGameData(user_data, SAVED_DATA_PATH);
}

// A word counts as learned if the last answer for it was correct
int countLearned(const json& words) {
    int learned = 0;
    for (const auto& [uuid, word] : words.items()) {
        if (user_data["wordStats"].contains(uuid) && !user_data["wordStats"][uuid]["repetition"].get<bool>()) {
            learned++;
        }
    }
    return learned;
}
