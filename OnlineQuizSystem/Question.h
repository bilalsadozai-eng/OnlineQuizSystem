#ifndef QUESTION_H
#define QUESTION_H

#include <string>
using namespace std;

class Question {
private:
    string questionText;
    string optionA, optionB, optionC, optionD;
    char correctOption;

public:
    void setQuestion(string q, string a, string b, string c, string d, char correct);

    void displayQuestion();

    bool checkAnswer(char answer);

    string getFormattedQuestion();
};

#endif