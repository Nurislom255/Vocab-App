#pragma once
#include <iostream>
#include <vector>
#include <unordered_map>

struct Question {
    std::vector<std::string> uuids;
    std::string correcctUUID;
};

struct Bot {
    std::string name;
    int correctChance; // percent
    int minTime;       // seconds
    int maxTime;
    int score = 0;
};
