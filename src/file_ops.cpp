#include "file_ops.h"

// ###################################
// Saving USER DATA
// ###################################
void updateGameHistory(json& savedData, const std::string updateType) {
    json& history = savedData["gameHistory"];
    if (updateType == "bestScore") {
        history["bestScore"] = history["bestScore"].get<int>() + 1;
    } else if (updateType == "totalGamesPlayed") {
        history["totalGamesPlayed"] = history["totalGamesPlayed"].get<int>() + 1;
    } else if (updateType == "longestCorrectAnswerStreak") {
        history["longestCorrectAnswerStreak"] = history["longestCorrectAnswerStreak"].get<int>() + 1;
    }
}
void updateWordStats(json& savedData, const std::string uuid, bool correct) {
    if (!savedData["wordStats"].contains(uuid)) {
        savedData["wordStats"][uuid] = {
            {"correct", 0},
            {"incorrect", 0},
            {"seen", 0},
            {"lastSeen", ""},
            {"repetition", false}
        };
    }
    json& stats = savedData["wordStats"][uuid];
    if (correct) {
        stats["correct"] = stats["correct"].get<int>() + 1;
    } else {
        stats["incorrect"] = stats["incorrect"].get<int>() + 1;
    }
    stats["seen"] = stats["seen"].get<int>() + 1;
    stats["lastSeen"] = giveTime();
    stats["repetition"] = !correct;
}
void updateSearchHistory(json& savedData, const std::vector<std::string>& uuids) {
    for (const std::string& uuid : uuids) {
        if (savedData["searchHistory"].contains(uuid)) {
            savedData["searchHistory"][uuid] = savedData["searchHistory"][uuid].get<int>() + 1;
        } else {
            savedData["searchHistory"][uuid] = 1;
        }
    }
}
void updateUserStats(json& savedData, int coins) {
    savedData["userStats"]["coins"] = savedData["userStats"]["coins"].get<int>() + coins;
}

void saveGameData(json& savedData, std::string fileName) {
    std::ofstream output (fileName);
    if (output.is_open()) {
        output << savedData.dump(4);
    }
}

json parseJSONFile (const std::string& path) {
    json parsed;
    std::ifstream jsonFile (path);
    if (!jsonFile) {
        std::cout << "Could not load file in " << path << '\n';
        return parsed;
    }
    parsed = json::parse(jsonFile);
    jsonFile.close();
    return parsed;
}
void updateSubjectHistory(json& savedData, const std::string subject, int learned) {
    savedData["subjectHistory"][subject]["learned"] = learned;
    savedData["subjectHistory"][subject]["lastStudied"] = giveTime();
}
int toNumber(const std::string& text) {
    if (text.empty() || text.size() > 9) return -1;
    for (char c : text) {
        if (!std::isdigit(c)) return -1;
    }
    return std::stoi(text);
}
std::string giveTime () {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    char text[11];
    std::strftime(text, sizeof(text), "%Y-%m-%d", t);
    std::string date = text;
    return date;
}