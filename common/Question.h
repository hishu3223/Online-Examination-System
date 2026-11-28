#pragma once
#include <string>
#include <vector>

struct Question {
    int id{};
    std::string text;
    std::vector<std::string> options;
    char correctOption{'A'};
    int marks{1};
};
