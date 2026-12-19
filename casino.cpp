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

class Player : public Person {
    int chips = 0;
public:
    Player(string i, string n, string e) : Person(i, n, e) {}

    string getInfo() override {
        return name + " | Chips: " + to_string(chips);
    }

    void buyChips(int amount) {
        int c = amount / 10;
        chips += c;
        cout << c << " chips added. Total: " << chips << "\n";
    }

    bool bet(int b) {
        if (b > chips) {
            cout << "Not enough chips\n";
            return false;
        }
        chips -= b;
        return true;
    }

    void addChips(int c) {
        chips += c;
    }

    int cashOut() {
        int money = chips * 10;
        chips = 0;
        return money;
    }
};

class Game {
public:
    virtual int play(int bet, string &msg) = 0;
    virtual string name() = 0;
};
