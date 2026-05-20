#include "Question.h"
#include <iostream>
using namespace std;

void Question::setQuestion(string q, string a, string b, string c, string d, char correct) {
    questionText = q;
    optionA = a;
    optionB = b;
    optionC = c;
    optionD = d;
    correctOption = correct;
}

void Question::displayQuestion() {
    cout << "\n" << questionText << endl;
    cout << "A. " << optionA << endl;
    cout << "B. " << optionB << endl;
    cout << "C. " << optionC << endl;
    cout << "D. " << optionD << endl;
}

bool Question::checkAnswer(char answer) {
    return toupper(answer) == correctOption;
}

string Question::getFormattedQuestion() {
    return questionText + "\n" + optionA + "\n" + optionB + "\n" + optionC + "\n" + optionD + "\n" + correctOption;
}
