#include "file_ops.h"

// ###################################
// Saving USER DATA
// ###################################
void updateGameHistory(json& savedData, const std::string updateType) {
    if (updateType == "bestScore") {
        savedData["gameHistory"]["bestScore"] += 1;
    } else if (updateType == "totalGamesPlayed") {
        savedData["gameHistory"]["totalGamesPlayed"] += 1;
    } else if (updateType == "longestCorrectAnswerStreak") {
        savedData["gameHistory"]["longestCorrectAnswerStreak"] += 1;
    }
}
void updateWordStats(json& savedData, const std::string uuid, bool correct) {
    if (savedData["wordStats"].contains(uuid)) {

    } else {
    }
}
void updateSearchHistory(json& savedData) {

}
void updateUserStats(json& savedData) {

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
void saveSearchHistory (const std::vector<std::string>& searchWords) {
    std::ifstream file("saved.json");
    if (!file) {
        std::cerr << "Could not load file\n";
        return;
    }
    json j = json::parse(file);
    for (const std::string& item : searchWords) {
        j["searchHistory"].push_back(item);
    }
    file.close();
    std::ofstream output ("saved.json");
    if (output.is_open()) {
        output << j.dump(4);
    }
}
void saveSubjectHistory () {

}
void saveGameHistory () {
    
}
std::string giveTime () {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    char text[11];
    std::strftime(text, sizeof(text), "%Y-%m-%d", t);
    std::string date = text;
    return date;
}