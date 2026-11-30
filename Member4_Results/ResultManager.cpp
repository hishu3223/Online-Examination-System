#include "ResultManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <filesystem>

using namespace std;

ResultManager::ResultManager(const string& path) : filePath(path) {}

void ResultManager::displayResult(const ExamResult& r) const {
    cout << "\n========================================\n";
    cout << "              EXAM SCORECARD\n";
    cout << "========================================\n";
    cout << "Student Name : " << r.studentName << "\n";
    cout << "Obtained     : " << r.obtainedMarks << " / " << r.totalMarks << "\n";
    cout << fixed << setprecision(2);
    cout << "Percentage   : " << r.percentage << "%\n";
    cout << "Status       : " << (r.percentage >= 40.0 ? "PASS" : "FAIL") << "\n";
    cout << "----------------------------------------\n";
    cout << "Question ID | Your Answer | Correct Answer | Marks\n";
    for (const auto& a : r.answerDetails) {
        cout << setw(11) << a.questionId << " | "
             << setw(11) << a.selectedOption << " | "
             << setw(14) << a.correctOption << " | "
             << a.marksAwarded << "\n";
    }
    cout << "========================================\n";
}

void ResultManager::saveResult(const ExamResult& r) const {
    filesystem::path p(filePath);
    if (p.has_parent_path()) filesystem::create_directories(p.parent_path());

    ofstream out(filePath, ios::app);
    if (!out) {
        cerr << "Error: Could not save result.\n";
        return;
    }
    out << quoted(r.studentName) << ' ' << r.obtainedMarks << ' '
        << r.totalMarks << ' ' << fixed << setprecision(2) << r.percentage << '\n';
}

void ResultManager::viewAllResults() const {
    ifstream in(filePath);
    if (!in) {
        cout << "No saved results yet.\n";
        return;
    }
    cout << "\n========== ALL EXAM RESULTS ==========\n";
    string name;
    int obtained, total;
    double percentage;
    bool found = false;
    while (in >> quoted(name) >> obtained >> total >> percentage) {
        found = true;
        cout << "Student: " << name << " | Marks: " << obtained << "/" << total
             << " | Percentage: " << fixed << setprecision(2) << percentage
             << "% | " << (percentage >= 40.0 ? "PASS" : "FAIL") << "\n";
    }
    if (!found) cout << "No saved results yet.\n";
}
