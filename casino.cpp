#include <iostream>
#include <map>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
using namespace std;

class Person {
protected:
    string id, name, email;
public:
    Person(string i, string n, string e) : id(i), name(n), email(e) {}
    virtual string getInfo() = 0;
};
