#pragma once
#include <iostream>
#include <fstream>
#include "json.hpp"
using json = nlohmann::json;

json parseJSONFile (const std::string& path);
void saveSearch (const std::vector<std::string>& searchWords);