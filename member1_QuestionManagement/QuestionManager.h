#pragma once
#include "../common/Question.h"
#include <vector>
#include <string>

class QuestionManager {
private:
    std::vector<Question> questions;
    std::string filePath;

    void saveToFile() const;
    void loadFromFile();

public:
    explicit QuestionManager(const std::string& path = "data/questions.txt");
    void addQuestion();
    void viewAllQuestions() const;
    void searchQuestion() const;
    void updateQuestion();
    void deleteQuestion();
    const std::vector<Question>& getQuestions() const;
};
