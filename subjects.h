#pragma once
#include <iostream>
#include <vector>
#include "json.hpp"
using json = nlohmann::json;

void showSubjects(const json& allWords);