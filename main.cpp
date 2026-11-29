#include <iostream>
#include <limits>
#include "Member1_QuestionManagement/QuestionManager.h"
#include "Member2_ConductExam/Exam.h"
#include "Member3_Evaluation/Evaluator.h"
#include "Member4_Results/ResultManager.h"

using namespace std;

void showMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "       ONLINE EXAMINATION SYSTEM\n";
    cout << "          QUESTION MANAGEMENT\n";
    cout << "========================================\n";
    cout << "1. Add New Question\n";
    cout << "2. View All Questions\n";
    cout << "3. Search Question\n";
    cout << "4. Update Question\n";
    cout << "5. Delete Question\n";
    cout << "6. Conduct Exam\n";
    cout << "7. View All Results\n";
    cout << "8. Exit\n";
    cout << "========================================\n";
    cout << "Enter your choice: ";
}

int main() {
    QuestionManager questionManager;
    Exam exam;
    Evaluator evaluator;
    ResultManager resultManager;

    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number from 1 to 8.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: questionManager.addQuestion(); break;
            case 2: questionManager.viewAllQuestions(); break;
            case 3: questionManager.searchQuestion(); break;
            case 4: questionManager.updateQuestion(); break;
            case 5: questionManager.deleteQuestion(); break;
            case 6: {
                ExamAttempt attempt = exam.conductExam(questionManager.getQuestions());
                if (!attempt.studentName.empty()) {
                    ExamResult result = evaluator.evaluate(attempt, questionManager.getQuestions());
                    resultManager.displayResult(result);
                    resultManager.saveResult(result);
                }
                break;
            }
            case 7: resultManager.viewAllResults(); break;
            case 8: cout << "Thank you for using Online Examination System.\n"; break;
            default: cout << "Invalid choice. Please select 1 to 8.\n";
        }
    } while (choice != 8);

    return 0;
}
