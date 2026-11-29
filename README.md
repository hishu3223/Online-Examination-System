# Online Examination System (C++)

## Module
- Member 1 — Himanshu Suthar: `Member1_QuestionManagement/` `common/`
- Member 2 — Himanshu Purohit: `Member2_ConductExam/`
- Member 3 — Hina: `Member3_Evaluation/`
- Member 4 — Himanshu Prajapati: `Member4_Results/`
- Project integration / entry point: `main.cpp`

## Requirements
- C++17 compiler (g++ recommended)
- Run commands from the repository root folder

## Compile (Windows PowerShell / Linux / macOS)
```bash
g++ -std=c++17 main.cpp Member1_QuestionManagement/QuestionManager.cpp Member2_ConductExam/Exam.cpp Member3_Evaluation/Evaluator.cpp Member4_Results/ResultManager.cpp -o OnlineExamSystem
```

On Windows:
```powershell
.\OnlineExamSystem.exe
```

On Linux/macOS:
```bash
./OnlineExamSystem
```

The program creates `data/questions.txt` and `data/results.txt` automatically when needed. Keep the `data` folder in the same working directory when running the program so saved data remains available.

## Important integration rule
Do not rename the `common/` folder, header files, class names, method names, or module paths unless all four modules and `main.cpp` are updated together.
