#include "Quiz.h"
#include <cctype>

Quiz::Quiz()
{
    score = 0;
}

void Quiz::loadQuestions()
{
    questions.clear();
    ifstream file("questions.txt");
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;
        stringstream ss(line);
        string s, a, b, c, d, ans;
        if (!getline(ss, s, '|') || !getline(ss, a, '|') ||
            !getline(ss, b, '|') || !getline(ss, c, '|') ||
            !getline(ss, d, '|') || !getline(ss, ans, '|'))
            continue;
        if (ans.empty())
            continue;
        char correct = (char)toupper(ans[0]);
        if (correct != 'A' && correct != 'B' && correct != 'C' && correct != 'D')
            continue;
        questions.push_back(Question(s, a, b, c, d, correct));
    }
    file.close();
}

void Quiz::addQuestion()
{
    int count;
    cout << "\n--- Add New Questions ---\n";
    cout << "How many questions do you want to add? ";
    cin >> count;

    if (cin.fail() || count <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid count! Please enter a positive number.\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        string s, a, b, c, d;
        char ans;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n===== Question " << i + 1 << " of " << count << " =====\n";
        cout << "Enter Question: ";
        getline(cin, s);
        if (s.empty())
        {
            cout << "Question cannot be empty! Skipping this question.\n";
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
            ans = (char)toupper(ans);
        } while (ans != 'A' && ans != 'B' && ans != 'C' && ans != 'D');

        questions.push_back(Question(s, a, b, c, d, ans));
        cout << "✓ Question " << i + 1 << " added.\n";
    }

    // Save all questions to file
    ofstream file("questions.txt", ios::app);
    if (!file.is_open())
    {
        cout << "\nError: Could not save questions to file.\n";
        return;
    }

    file.close();
    ofstream outFile("questions.txt");
    for (const auto &q : questions)
    {
        outFile << q.getData() << endl;
    }
    outFile.close();

    cout << "\n✓ All " << count << " questions saved successfully!\n";
    loadQuestions(); // refresh internal vector
}

void Quiz::viewQuestions()
{
    loadQuestions();
    if (questions.empty())
    {
        cout << "\nNo questions available. Add questions from Admin panel.\n";
        return;
    }
    for (int i = 0; i < (int)questions.size(); i++)
    {
        cout << "\nQuestion " << i + 1 << endl;
        questions[i].displayQuestion();
    }
}

void Quiz::startQuiz(string studentName)
{
    loadQuestions();
    if (questions.empty())
    {
        cout << "\nNo questions available for the quiz yet.\n";
        return;
    }
    score = 0;
    char answer;
    cout << "\n=========== QUIZ STARTED ===========\n";
    for (int i = 0; i < (int)questions.size(); i++)
    {
        cout << "\nQuestion " << i + 1 << endl;
        questions[i].displayQuestion();
        do
        {
            cout << "Enter Your Answer (A/B/C/D): ";
            cin >> answer;
            answer = (char)toupper(answer);
        } while (answer != 'A' && answer != 'B' && answer != 'C' && answer != 'D');
        if (questions[i].checkAnswer(answer))
        {
            score++;
        }
    }
    int total = (int)questions.size();
    cout << "\n====================================\n";
    cout << "Quiz Completed!\n";
    cout << "Your Score: " << score << " / " << total << endl;
    saveResult(studentName, score, total);
}

void Quiz::saveResult(string studentName, int marks, int total)
{
    ofstream file("results.txt", ios::app);
    if (!file.is_open())
    {
        cout << "\nWarning: Could not save result to file.\n";
        return;
    }
    file << "Student: " << studentName
         << " | Score: " << marks << "/" << total << endl;
    file.close();
}

void Quiz::viewResults(const string &studentFilter)
{
    ifstream file("results.txt");
    if (!file.is_open())
    {
        cout << "\nNo results found.\n";
        return;
    }
    string line;
    bool found = false;
    cout << "\n=========== QUIZ RESULTS ===========\n";
    while (getline(file, line))
    {
        if (line.empty())
            continue;
        if (!studentFilter.empty())
        {
            string key = "Student: " + studentFilter;
            if (line.find(key) == string::npos)
                continue;
        }
        cout << line << endl;
        found = true;
    }
    if (!found)
    {
        cout << "No results found.\n";
    }
    file.close();
}