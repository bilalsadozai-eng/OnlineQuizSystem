#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include "Quiz.h"

class Student : public Person {
public:
    void takeQuiz() {
        Quiz q;
        q.loadQuestions();
        q.startQuiz(name);
    }
};

#endif
