#include "Exam.h"
#include <iostream>
#include <limits>
#include <cctype>

using namespace std;

ExamAttempt Exam::conductExam(const vector<Question>& questions) const {
    ExamAttempt attempt;
    if (questions.empty()) {
        cout << "There are no questions. Add questions before conducting an exam.\n";
        return attempt;
    }

    cout << "\nEnter student name: ";
    getline(cin >> ws, attempt.studentName);
    if (attempt.studentName.empty()) {
        cout << "Student name cannot be empty. Exam cancelled.\n";
        return {};
    }

    cout << "\n========== EXAM STARTED ==========\n";
    cout << "Student: " << attempt.studentName << "\n";
    cout << "Answer each question by entering A, B, C or D.\n";

    for (size_t i = 0; i < questions.size(); ++i) {
        const auto& q = questions[i];
        cout << "\nQ" << i + 1 << ". " << q.text << " (" << q.marks << " marks)\n";
        for (int j = 0; j < 4; ++j)
            cout << static_cast<char>('A' + j) << ". " << q.options[j] << "\n";

        char answer;
        while (true) {
            cout << "Your answer (A/B/C/D): ";
            if (cin >> answer) {
                answer = static_cast<char>(toupper(static_cast<unsigned char>(answer)));
                if (answer >= 'A' && answer <= 'D') break;
            }
            cout << "Invalid choice. Enter A, B, C or D.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        attempt.answers.push_back({q.id, answer});
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n========== EXAM SUBMITTED ==========\n";
    return attempt;
}
