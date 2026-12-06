#pragma once
#include <iostream>
#include <vector>
#include "json.hpp"
#include "file_ops.h"
#include "games.h"
using json = nlohmann::json;

void showSubjects(const json& allWords);
bool isUnlocked(const std::string& subject);
int unlockPrice();
void buySubject(const std::string& subject);
void learnSubject(const json& allWords, const std::string& subject);
int countLearned(const json& words);
