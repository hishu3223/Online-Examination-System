#pragma once
#include <string>
#include <vector>

struct AnswerRecord {
    int questionId{};
    char selectedOption{'-'};
};

struct ExamAttempt {
    std::string studentName;
    std::vector<AnswerRecord> answers;
};

struct EvaluatedAnswer {
    int questionId{};
    char selectedOption{'-'};
    char correctOption{'A'};
    bool isCorrect{false};
    int marksAwarded{0};
};

struct ExamResult {
    std::string studentName;
    int totalMarks{0};
    int obtainedMarks{0};
    double percentage{0.0};
    std::vector<EvaluatedAnswer> answerDetails;
};
