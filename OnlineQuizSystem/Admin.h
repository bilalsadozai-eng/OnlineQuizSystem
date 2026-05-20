#ifndef ADMIN_H
#define ADMIN_H

#include "Person.h"
#include <fstream>
#include <iostream>
using namespace std;

class Admin : public Person {
public:
    void addQuestion() {
        string q, a, b, c, d;
        char correct;

        cin.ignore();

        cout << "Enter Question: ";
        getline(cin, q);

        cout << "Option A: ";
        getline(cin, a);

        cout << "Option B: ";
        getline(cin, b);

        cout << "Option C: ";
        getline(cin, c);

        cout << "Option D: ";
        getline(cin, d);

        cout << "Correct Option (A/B/C/D): ";
        cin >> correct;

        ofstream file("questions.txt", ios::app);

        file << q << endl;
        file << a << endl;
        file << b << endl;
        file << c << endl;
        file << d << endl;
        file << correct << endl;

        file.close();

        cout << "Question Added Successfully!" << endl;
    }
};

#endif
