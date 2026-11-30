#pragma once
#include "../common/Question.h"
#include "../common/ExamTypes.h"
#include <vector>

class Evaluator {
public:
    ExamResult evaluate(const ExamAttempt& attempt,
                        const std::vector<Question>& questions) const;
};
