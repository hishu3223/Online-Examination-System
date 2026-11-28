#include "QuestionManager.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <filesystem>
#include <cctype>

using namespace std;

namespace {
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
char readOption(const string& prompt) {
    char value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            value = static_cast<char>(toupper(static_cast<unsigned char>(value)));
            if (value >= 'A' && value <= 'D') {
                clearInput();
                return value;
            }
        }
        cout << "Please enter A, B, C or D.\n";
        clearInput();
    }
}
}

QuestionManager::QuestionManager(const string& path) : filePath(path) {
    loadFromFile();
}

void QuestionManager::loadFromFile() {
    questions.clear();
    ifstream in(filePath);
    if (!in) return;

    Question q;
    while (in >> q.id) {
        in >> quoted(q.text);
        q.options.resize(4);
        for (auto& option : q.options) in >> quoted(option);
        in >> q.correctOption >> q.marks;
        if (in) questions.push_back(q);
        else break;
    }
}

void QuestionManager::saveToFile() const {
    filesystem::path p(filePath);
    if (p.has_parent_path()) filesystem::create_directories(p.parent_path());

    ofstream out(filePath);
    if (!out) {
        cerr << "Error: Could not save questions to " << filePath << "\n";
        return;
    }
    for (const auto& q : questions) {
        out << q.id << ' ' << quoted(q.text) << ' ';
        for (const auto& option : q.options) out << quoted(option) << ' ';
        out << q.correctOption << ' ' << q.marks << '\n';
    }
}

void QuestionManager::addQuestion() {
    Question q;
    q.id = 1;
    for (const auto& existing : questions) q.id = max(q.id, existing.id + 1);

    cout << "\n--- Add New Question ---\n";
    cout << "Enter question: ";
    getline(cin >> ws, q.text);
    if (q.text.empty()) {
        cout << "Question cannot be empty.\n";
        return;
    }

    q.options.resize(4);
    const char labels[] = {'A', 'B', 'C', 'D'};
    for (int i = 0; i < 4; ++i) {
        cout << "Option " << labels[i] << ": ";
        getline(cin, q.options[i]);
        if (q.options[i].empty()) {
            cout << "Option cannot be empty. Question not added.\n";
            return;
        }
    }
    q.correctOption = readOption("Correct option (A/B/C/D): ");
    cout << "Marks for this question (positive number): ";
    while (!(cin >> q.marks) || q.marks <= 0) {
        cout << "Enter a positive whole number: ";
        clearInput();
    }
    clearInput();

    questions.push_back(q);
    saveToFile();
    cout << "Question added successfully. ID: " << q.id << "\n";
}

void QuestionManager::viewAllQuestions() const {
    cout << "\n--- All Questions ---\n";
    if (questions.empty()) {
        cout << "No questions available. Add questions first.\n";
        return;
    }
    for (const auto& q : questions) {
        cout << "\nID: " << q.id << "\n" << q.text << "\n";
        for (int i = 0; i < 4; ++i)
            cout << static_cast<char>('A' + i) << ". " << q.options[i] << "\n";
        cout << "Marks: " << q.marks << "\n";
    }
}

void QuestionManager::searchQuestion() const {
    if (questions.empty()) {
        cout << "No questions available.\n";
        return;
    }
    int id;
    cout << "Enter question ID to search: ";
    if (!(cin >> id)) { clearInput(); cout << "Invalid ID.\n"; return; }
    clearInput();

    for (const auto& q : questions) {
        if (q.id == id) {
            cout << "\nID: " << q.id << "\n" << q.text << "\n";
            for (int i = 0; i < 4; ++i)
                cout << static_cast<char>('A' + i) << ". " << q.options[i] << "\n";
            cout << "Marks: " << q.marks << "\n";
            return;
        }
    }
    cout << "Question with ID " << id << " was not found.\n";
}

void QuestionManager::updateQuestion() {
    int id;
    cout << "Enter question ID to update: ";
    if (!(cin >> id)) { clearInput(); cout << "Invalid ID.\n"; return; }
    clearInput();

    for (auto& q : questions) {
        if (q.id != id) continue;
        cout << "Current question: " << q.text << "\n";
        cout << "Enter new question: ";
        getline(cin, q.text);
        for (int i = 0; i < 4; ++i) {
            cout << "New option " << static_cast<char>('A' + i) << ": ";
            getline(cin, q.options[i]);
        }
        q.correctOption = readOption("New correct option (A/B/C/D): ");
        cout << "New marks: ";
        while (!(cin >> q.marks) || q.marks <= 0) {
            cout << "Enter a positive whole number: ";
            clearInput();
        }
        clearInput();
        saveToFile();
        cout << "Question updated successfully.\n";
        return;
    }
    cout << "Question with ID " << id << " was not found.\n";
}

void QuestionManager::deleteQuestion() {
    int id;
    cout << "Enter question ID to delete: ";
    if (!(cin >> id)) { clearInput(); cout << "Invalid ID.\n"; return; }
    clearInput();

    for (auto it = questions.begin(); it != questions.end(); ++it) {
        if (it->id == id) {
            questions.erase(it);
            saveToFile();
            cout << "Question deleted successfully.\n";
            return;
        }
    }
    cout << "Question with ID " << id << " was not found.\n";
}

const vector<Question>& QuestionManager::getQuestions() const {
    return questions;
}
