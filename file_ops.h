#pragma once
#include <iostream>
#include <fstream>
#include <filesystem>
#include "json.hpp"
#include <ctime>
using json = nlohmann::json;

json parseJSONFile (const std::string& path);
void saveSearchHistory (const std::vector<std::string>& searchWords);

// Separate functions for updating user data
void updateGameHistory(json& savedData, std::string updateType);
void updateWordStats(json& savedData);
void updateSearchHistory(json& savedData);
void updateUserStats(json& savedData);
void updateSubjectHistory(json& savedData); // TODO: will be seen in the future

// Separate function for saving current game moment
void saveGameData(json& savedData, std::string fileName);

std::string giveTime ();
// Adding days to date - current + ddays*hours*minuts*seconds
// stopwatch - set a deadline once, then compare against it
// spaced repetition - set deadline, then deadline <= current