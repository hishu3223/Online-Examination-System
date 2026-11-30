#pragma once
#include "../common/ExamTypes.h"
#include <string>

class ResultManager {
private:
    std::string filePath;
public:
    explicit ResultManager(const std::string& path = "data/results.txt");
    void displayResult(const ExamResult& result) const;
    void saveResult(const ExamResult& result) const;
    void viewAllResults() const;
};
