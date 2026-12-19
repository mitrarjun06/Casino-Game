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

class Blackjack : public Game {
public:
    int play(int bet, string &msg) override {
        int p1 = rand()%10+1, p2 = rand()%10+1;
        int d1 = rand()%10+1, d2 = rand()%10+1;
        int pv = p1 + p2;
        int dv = d1 + d2;

        cout << "  Your hand : " << p1 << " + " << p2 << " = " << pv << "\n";
        cout << "  Dealer    : " << d1 << " + ?\n";

        char ch;
        cout << "  Hit (h) or Stand (s)? ";
        cin >> ch;

        if (ch == 'h') {
            int c = rand()%10+1;
            pv += c;
            cout << "  New total : " << pv << "\n";
        }

        while (dv < 17) dv += rand()%10+1;
        cout << "  Dealer    : " << dv << "\n";

        if (pv > 21) { msg = "BUST - You lose!"; return 0; }
        if (dv > 21) { msg = "Dealer busts - You WIN!"; return bet*2; }
        if (pv > dv) { msg = "You WIN!"; return bet*2; }
        if (pv == dv){ msg = "PUSH - Tie!"; return bet; }

        msg = "Dealer wins!";
        return 0;
    }

    string name() override { return "Blackjack"; }
};

class Dice : public Game {
public:
    int play(int bet, string &msg) override {
        int guess;
        cout << "  Guess the sum of two dice (2 to 12): ";
        cin >> guess;

        int d1 = rand()%6+1;
        int d2 = rand()%6+1;
        int tot = d1 + d2;

        cout << "  Dice : " << d1 << " + " << d2 << " = " << tot << "\n";

        if (guess == tot) {
            msg = "Correct! x5 payout - You WIN!";
            return bet * 5;
        }

        msg = "Wrong! The total was " + to_string(tot) + ".";
        return 0;
    }

    string name() override { return "Dice Roll"; }
};
