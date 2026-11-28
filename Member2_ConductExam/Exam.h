#pragma once
#include "../common/Question.h"
#include "../common/ExamTypes.h"
#include <vector>

class Exam {
public:
    ExamAttempt conductExam(const std::vector<Question>& questions) const;
};
