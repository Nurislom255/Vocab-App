#pragma once
#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>
#include <cctype>
#include "json.hpp"
#include <ctime>
using json = nlohmann::json;

extern json user_data;
extern const std::string SAVED_DATA_PATH;

json parseJSONFile (const std::string& path);
std::string executableDir();
// Fills in any missing or null fields of the saved user data with defaults
json withDefaultUserData(json data);

// Separate functions for updating user data
void updateGameHistory(json& savedData, std::string updateType);
void updateWordStats(json& savedData, const std::string uuid, bool correct);
void updateSearchHistory(json& savedData, const std::vector<std::string>& uuids);
void updateUserStats(json& savedData, int coins);
void updateSubjectHistory(json& savedData, const std::string subject, int learned);

// Separate function for saving current game moment
void saveGameData(json& savedData, std::string fileName);

std::string giveTime ();
int toNumber(const std::string& text); // -1 if text is not a number
// Adding days to date - current + ddays*hours*minuts*seconds
// stopwatch - set a deadline once, then compare against it
// spaced repetition - set deadline, then deadline <= current
