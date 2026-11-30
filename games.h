#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <cstdlib>
#include <chrono>
#include <iomanip>
#include "types.h"
#include "json.hpp"
#include "file_ops.h"
using json = nlohmann::json;
extern const std::string tild;

void showGames (const json& allWords);
json chooseTopic(const json& allWords);
json selectWords(const json& allWords, const std::string currentTopic);
std::vector<Question> selectQuestions(const json& words, int count = 10, int optionCount = 4);
void playMultipleChoice(const json& words);
void playMultiplayer(const json& words);
void playMatchingWords(const json& words);

// Helpers
int chooseMode();
std::string wordText(const json& word, int mode, bool isPrompt);
void recordAnswer(const std::string& uuid, bool correct, int score, int streak);
void finishGame();
void waitForEnter();
