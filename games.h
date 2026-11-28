#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <cstdlib>
#include "types.h"
#include "json.hpp"
using json = nlohmann::json;
extern const std::string tild;

void showGames (const json& allWords);
json chooseTopic(const json& allWords);
json selectWords(const json& allWords, const std::string currentTopic);
std::vector<Question> selectQuestions(const json& words, int count = 10, int optionCount = 4);
void playMultipleChoice(const json& words);
void playMultiplayer(const json& words);
void playMatchingWords(const json& words);