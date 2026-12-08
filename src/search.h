#pragma once
#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
#include "json.hpp"
using json = nlohmann::json;

void showSearch(const json& allWords);
void searchWord(const json& allWords, const std::string input, const int limit = 10, const bool showSimilar = true);