#include "Evaluator.h"

ExamResult Evaluator::evaluate(const ExamAttempt& attempt,
                               const std::vector<Question>& questions) const {
    ExamResult result;
    result.studentName = attempt.studentName;

    for (const auto& q : questions) result.totalMarks += q.marks;

    for (const auto& answer : attempt.answers) {
        for (const auto& q : questions) {
            if (q.id == answer.questionId) {
                EvaluatedAnswer detail;
                detail.questionId = q.id;
                detail.selectedOption = answer.selectedOption;
                detail.correctOption = q.correctOption;
                detail.isCorrect = (answer.selectedOption == q.correctOption);
                detail.marksAwarded = detail.isCorrect ? q.marks : 0;
                result.obtainedMarks += detail.marksAwarded;
                result.answerDetails.push_back(detail);
                break;
            }
        }
    }

    if (result.totalMarks > 0)
        result.percentage = (100.0 * result.obtainedMarks) / result.totalMarks;
    return result;
}
