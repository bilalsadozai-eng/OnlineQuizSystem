#ifndef PERSON_H
#define PERSON_H

#include <string>
using namespace std;

class Person {
protected:
    string name;
    int id;

public:
    void setPerson(string n, int i) {
        name = n;
        id = i;
    }

    string getName() {
        return name;
    }

    int getId() {
        return id;
    }
};

#endif
