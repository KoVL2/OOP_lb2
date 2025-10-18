#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

class Account {
private:
    string owner;    // прізвище власника
    string number;   // номер рахунку
    double percent;  // відсоток нарахування
    double balance;  // баланс (грн)

public:
    // базові методи
    void Init(string owner, string number, double percent, double balance);
    void Display();     // вивід на екран
    string toString();  // перетворення в рядок

    // операції
    void changeOwner(string newOwner);
    void withdraw(double amount);
    void deposit(double amount);
    void addInterest();

    // конвертації
    double toUSD(double rate = 40.0);
    double toEUR(double rate = 43.0);

    // перетворення суми в слова
    string sumToWords();
};

#endif