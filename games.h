#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <cstdlib>
#include "json.hpp"
using json = nlohmann::json;

void showGames (const json& allWords);
json chooseTopic(const json& allWords);
void playMultipleChoice(const json& words);
void playMultiplayer(const json& words);
void playMatchingWords(const json& words);