#include "file_ops.h"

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
void saveSearch (const std::vector<std::string>& searchWords) {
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