# Online Quiz System

A console-based **C++ Object-Oriented Programming** project.  
Admin can manage questions, students can sign up, take quizzes, and view their results.

## Features

- **Admin Panel**
  - Add multiple questions at once
  - View, edit, delete questions
  - View all student results

- **Student Panel**
  - Sign up (username, password, roll number)
  - Login with credentials
  - Take MCQ quiz
  - View personal results

- **OOP Concepts Used**
  - Encapsulation (private data members)
  - Inheritance (Person → Student/Admin in multi-file version)
  - File handling (`questions.txt`, `students.txt`, `results.txt`)
  - Vectors (dynamic question storage)

## How to Compile & Run

### Requirements
- C++ compiler (MinGW / Visual Studio)
- Git (optional)

### Steps
1. Clone the repository  
   `git clone https://github.com/bilalsadozai-eng/OnlineQuizSystem.git`
2. Navigate to the folder  
   `cd OnlineQuizSystem`
3. Compile (single-file version)  
   `g++ main.cpp -o quiz`
4. Run  
   - Windows: `.\quiz.exe`  
   - Linux/Mac: `./quiz`

## Login Credentials

| Role     | Username | Password |
|----------|----------|----------|
| Admin    | `admin`  | `admin123` |
| Student  | (sign up first) | (user-defined) |

## File Structure
OnlineQuizSystem/
├── main.cpp # Single-file version (all code)
├── Quiz.h / Quiz.cpp # Multi-file version (optional)
├── Question.h / Question.cpp
├── Student.h / Admin.h / Person.h
├── questions.txt # Stores quiz questions (pipe-separated)
├── students.txt # Stores registered students
├── results.txt # Stores quiz results
└── README.md # This file

text

## Sample Run
========================================
ONLINE QUIZ MANAGEMENT SYSTEM
========================================

Admin Login

Student Sign Up

Student Login

Exit
Choice: 2
=== STUDENT SIGN-UP ===
Username: alihassan
Password: 1234
Roll Number: 101
✓ Sign-up successful!

text

## Future Improvements

- GUI using Qt or Windows Forms
- Timer for each question
- Question categories (OOP, DSA, Math)
- Password encryption

## Author

**Bilal Waheed** (bilalsadozai-eng)  
OOP Project – May 2026

## License

Open source for educational purposes.
