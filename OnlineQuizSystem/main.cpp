#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string trim(const string &str)
{
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos)
        return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

class Question
{
private:
    string text;
    string optionA, optionB, optionC, optionD;
    char correctAnswer;

public:
    Question() {}
    Question(string t, string a, string b, string c, string d, char ans)
        : text(t), optionA(a), optionB(b), optionC(c), optionD(d)
    {
        correctAnswer = toupper(ans);
    }
    void display(int index = -1) const
    {
        if (index != -1)
            cout << "\n--- Question " << index + 1 << " ---\n";
        cout << text << endl;
        cout << "A. " << optionA << endl;
        cout << "B. " << optionB << endl;
        cout << "C. " << optionC << endl;
        cout << "D. " << optionD << endl;
    }
    bool checkAnswer(char ans) const
    {
        return toupper(ans) == correctAnswer;
    }
    char getCorrect() const { return correctAnswer; }
    string getText() const { return text; }
    string getOptionA() const { return optionA; }
    string getOptionB() const { return optionB; }
    string getOptionC() const { return optionC; }
    string getOptionD() const { return optionD; }
    string toFileString() const
    {
        return text + "|" + optionA + "|" + optionB + "|" + optionC + "|" + optionD + "|" + correctAnswer;
    }
    static Question fromFileString(const string &line)
    {
        stringstream ss(line);
        string text, a, b, c, d, ans;
        getline(ss, text, '|');
        getline(ss, a, '|');
        getline(ss, b, '|');
        getline(ss, c, '|');
        getline(ss, d, '|');
        getline(ss, ans, '|');
        if (ans.empty())
            ans = "A";
        return Question(text, a, b, c, d, ans[0]);
    }
};

class QuizManager
{
private:
    vector<Question> questions;
    string questionsFile;
    void loadQuestions()
    {
        questions.clear();
        ifstream file(questionsFile);
        if (!file.is_open())
            return;
        string line;
        while (getline(file, line))
        {
            line = trim(line);
            if (line.empty())
                continue;
            questions.push_back(Question::fromFileString(line));
        }
        file.close();
    }
    void saveQuestions()
    {
        ofstream file(questionsFile);
        for (const auto &q : questions)
            file << q.toFileString() << endl;
        file.close();
    }

public:
    QuizManager(const string &file = "questions.txt") : questionsFile(file)
    {
        loadQuestions();
    }
    void refresh() { loadQuestions(); }

    void addQuestion()
    {
        int count;
        cout << "\n--- Add New Questions ---\n";
        cout << "How many questions do you want to add? ";
        cin >> count;
        if (cin.fail() || count <= 0)
        {
            clearInput();
            cout << "Invalid count!\n";
            return;
        }
        for (int i = 0; i < count; i++)
        {
            string text, a, b, c, d;
            char ans;
            clearInput();
            cout << "\n===== Question " << i + 1 << " of " << count << " =====\n";
            cout << "Enter Question: ";
            getline(cin, text);
            if (text.empty())
            {
                cout << "Question cannot be empty! Skipping.\n";
                continue;
            }
            cout << "Option A: ";
            getline(cin, a);
            cout << "Option B: ";
            getline(cin, b);
            cout << "Option C: ";
            getline(cin, c);
            cout << "Option D: ";
            getline(cin, d);
            do
            {
                cout << "Correct Option (A/B/C/D): ";
                cin >> ans;
                ans = toupper(ans);
            } while (ans != 'A' && ans != 'B' && ans != 'C' && ans != 'D');
            questions.push_back(Question(text, a, b, c, d, ans));
            cout << "✓ Question " << i + 1 << " added.\n";
        }
        saveQuestions();
        cout << "\n✓ All " << count << " questions saved!\n";
    }

    void viewQuestions()
    {
        if (questions.empty())
        {
            cout << "\nNo questions.\n";
            return;
        }
        for (size_t i = 0; i < questions.size(); ++i)
            questions[i].display(i);
    }

    void editQuestion()
    {
        if (questions.empty())
        {
            cout << "\nNo questions to edit.\n";
            return;
        }
        viewQuestions();
        int idx;
        cout << "\nEnter number to edit (1-" << questions.size() << "): ";
        cin >> idx;
        if (cin.fail() || idx < 1 || idx > (int)questions.size())
        {
            clearInput();
            cout << "Invalid.\n";
            return;
        }
        idx--;
        clearInput();
        string text, a, b, c, d;
        char ans;
        cout << "New Question (enter to keep): ";
        getline(cin, text);
        if (text.empty())
            text = questions[idx].getText();
        cout << "Option A [" << questions[idx].getOptionA() << "]: ";
        getline(cin, a);
        if (a.empty())
            a = questions[idx].getOptionA();
        cout << "Option B [" << questions[idx].getOptionB() << "]: ";
        getline(cin, b);
        if (b.empty())
            b = questions[idx].getOptionB();
        cout << "Option C [" << questions[idx].getOptionC() << "]: ";
        getline(cin, c);
        if (c.empty())
            c = questions[idx].getOptionC();
        cout << "Option D [" << questions[idx].getOptionD() << "]: ";
        getline(cin, d);
        if (d.empty())
            d = questions[idx].getOptionD();
        cout << "Correct [" << questions[idx].getCorrect() << "]: ";
        string anss;
        getline(cin, anss);
        if (!anss.empty())
            ans = toupper(anss[0]);
        else
            ans = questions[idx].getCorrect();
        questions[idx] = Question(text, a, b, c, d, ans);
        saveQuestions();
        cout << "✓ Updated.\n";
    }

    void deleteQuestion()
    {
        if (questions.empty())
        {
            cout << "\nNo questions.\n";
            return;
        }
        viewQuestions();
        int idx;
        cout << "\nEnter number to delete: ";
        cin >> idx;
        if (cin.fail() || idx < 1 || idx > (int)questions.size())
        {
            clearInput();
            cout << "Invalid.\n";
            return;
        }
        questions.erase(questions.begin() + idx - 1);
        saveQuestions();
        cout << "✓ Deleted.\n";
    }

    void takeQuiz(const string &studentName, int rollNo)
    {
        if (questions.empty())
        {
            cout << "\nNo questions available.\n";
            return;
        }
        int score = 0;
        char ans;
        cout << "\n===== QUIZ STARTED =====\n";
        cout << "Student: " << studentName << " (Roll: " << rollNo << ")\n";
        for (size_t i = 0; i < questions.size(); ++i)
        {
            questions[i].display(i);
            do
            {
                cout << "Your answer (A/B/C/D): ";
                cin >> ans;
                ans = toupper(ans);
            } while (ans != 'A' && ans != 'B' && ans != 'C' && ans != 'D');
            if (questions[i].checkAnswer(ans))
                score++;
        }
        float percent = (float)score / questions.size() * 100;
        cout << "\n===== QUIZ COMPLETED =====\n";
        cout << "Score: " << score << "/" << questions.size() << " (" << percent << "%)\n";
        ofstream result("results.txt", ios::app);
        if (result.is_open())
        {
            result << "Name: " << studentName << " | Roll: " << rollNo
                   << " | Score: " << score << "/" << questions.size()
                   << " | Percentage: " << percent << "%" << endl;
            result.close();
        }
    }

    void viewAllResults()
    {
        ifstream file("results.txt");
        if (!file.is_open())
        {
            cout << "\nNo results.\n";
            return;
        }
        string line;
        cout << "\n===== ALL RESULTS =====\n";
        while (getline(file, line))
            if (!line.empty())
                cout << line << endl;
        file.close();
    }

    void viewMyResults(int rollNo)
    {
        ifstream file("results.txt");
        if (!file.is_open())
        {
            cout << "\nNo results.\n";
            return;
        }
        string line;
        bool found = false;
        string key = "Roll: " + to_string(rollNo);
        cout << "\n===== YOUR RESULTS =====\n";
        while (getline(file, line))
        {
            if (line.find(key) != string::npos)
            {
                cout << line << endl;
                found = true;
            }
        }
        if (!found)
            cout << "No results for roll " << rollNo << endl;
        file.close();
    }
};

class Admin
{
public:
    bool login()
    {
        string u, p;
        cout << "Admin Username: ";
        cin >> u;
        cout << "Admin Password: ";
        cin >> p;
        return (u == "admin" && p == "admin123");
    }
    void panel(QuizManager &q)
    {
        int ch;
        do
        {
            cout << "\n========== ADMIN PANEL ==========\n";
            cout << "1. Add Question\n2. View Questions\n3. Edit Question\n4. Delete Question\n5. View All Results\n6. Logout\nChoice: ";
            cin >> ch;
            if (cin.fail())
            {
                clearInput();
                cout << "Invalid\n";
                continue;
            }
            switch (ch)
            {
            case 1:
                q.addQuestion();
                break;
            case 2:
                q.viewQuestions();
                break;
            case 3:
                q.editQuestion();
                break;
            case 4:
                q.deleteQuestion();
                break;
            case 5:
                q.viewAllResults();
                break;
            case 6:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid\n";
            }
        } while (ch != 6);
    }
};

// ================= STUDENT AUTHENTICATION (Sign-up & Login) =================
class StudentAuth
{
private:
    string studentsFile = "students.txt";

    bool userExists(const string &username)
    {
        ifstream file(studentsFile);
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            string existingUser;
            getline(ss, existingUser, '|');
            if (existingUser == username)
                return true;
        }
        return false;
    }

public:
    bool signUp()
    {
        string username, password;
        int rollNo;
        cout << "\n=== STUDENT SIGN-UP ===\n";
        cout << "Choose a username: ";
        cin >> username;
        if (userExists(username))
        {
            cout << "Username already taken! Try another.\n";
            return false;
        }
        cout << "Choose a password: ";
        cin >> password;
        cout << "Enter your Roll Number: ";
        cin >> rollNo;
        if (cin.fail())
        {
            clearInput();
            cout << "Invalid roll number. Sign-up failed.\n";
            return false;
        }

        ofstream outFile(studentsFile, ios::app);
        outFile << username << "|" << password << "|" << rollNo << endl;
        outFile.close();
        cout << "✓ Sign-up successful! You can now login.\n";
        return true;
    }

    bool login(string &loggedInUser, int &rollNo)
    {
        string username, password;
        cout << "\n=== STUDENT LOGIN ===\n";
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        ifstream file(studentsFile);
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            string existingUser, existingPass;
            int existingRoll;
            getline(ss, existingUser, '|');
            getline(ss, existingPass, '|');
            ss >> existingRoll;
            if (existingUser == username && existingPass == password)
            {
                loggedInUser = username;
                rollNo = existingRoll;
                return true;
            }
        }
        cout << "Invalid username or password!\n";
        return false;
    }
};

// ================= STUDENT SESSION (after login) =================
class StudentSession
{
private:
    string username;
    int rollNo;

public:
    void setDetails(const string &uname, int roll)
    {
        username = uname;
        rollNo = roll;
    }
    void takeQuiz(QuizManager &q)
    {
        q.takeQuiz(username, rollNo);
    }
    void viewResults(QuizManager &q)
    {
        q.viewMyResults(rollNo);
    }
};

int main()
{
    QuizManager quiz;
    Admin admin;
    StudentAuth studentAuth;
    StudentSession session;

    int choice;
    do
    {
        cout << "\n========================================\n";
        cout << "      ONLINE QUIZ MANAGEMENT SYSTEM     \n";
        cout << "========================================\n";
        cout << "1. Admin Login\n";
        cout << "2. Student Sign Up\n";
        cout << "3. Student Login\n";
        cout << "4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (cin.fail())
        {
            clearInput();
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice)
        {
        case 1: // Admin
            if (admin.login())
                admin.panel(quiz);
            else
                cout << "Invalid admin credentials!\n";
            break;
        case 2: // Student Sign Up
            studentAuth.signUp();
            break;
        case 3: // Student Login
        {
            string loggedInUser;
            int roll;
            if (studentAuth.login(loggedInUser, roll))
            {
                session.setDetails(loggedInUser, roll);
                int sub;
                do
                {
                    cout << "\n--- STUDENT MENU ---\n1. Start Quiz\n2. My Results\n3. Logout\nChoice: ";
                    cin >> sub;
                    if (cin.fail())
                    {
                        clearInput();
                        cout << "Invalid\n";
                        continue;
                    }
                    switch (sub)
                    {
                    case 1:
                        session.takeQuiz(quiz);
                        break;
                    case 2:
                        session.viewResults(quiz);
                        break;
                    case 3:
                        cout << "Logging out...\n";
                        break;
                    default:
                        cout << "Invalid\n";
                    }
                } while (sub != 3);
            }
            break;
        }
        case 4:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}