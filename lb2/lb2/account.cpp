#include "account.h"
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

void Account::Init(string own, string num, double perc, double bal) {
    owner = own;
    number = num;
    percent = perc;
    balance = bal;
}

void Account::Display() {
    cout << toString() << endl;
}

string Account::toString() {
    ostringstream ss;
    ss << "Власник: " << owner
        << " | Рахунок: " << number
        << " | Відсоток: " << percent << "%"
        << " | Баланс: " << balance << " грн";
    return ss.str();
}

void Account::changeOwner(string newOwner) {
    owner = newOwner;
    cout << "Власника змінено успішно!" << endl;
}

void Account::withdraw(double amount) {
    if (amount > balance)
        cout << "Недостатньо коштів на рахунку!" << endl;
    else {
        balance -= amount;
        cout << "Знято " << amount << " грн. Поточний баланс: " << balance << " грн" << endl;
    }
}

void Account::deposit(double amount) {
    balance += amount;
    cout << "Поповнено на " << amount << " грн. Поточний баланс: " << balance << " грн" << endl;
}

void Account::addInterest() {
    double added = balance * percent / 100.0;
    balance += added;
    cout << "Нараховано " << added << " грн відсотків. Поточний баланс: " << balance << " грн" << endl;
}

double Account::toUSD(double rate) {
    return balance / rate;
}

double Account::toEUR(double rate) {
    return balance / rate;
}

//допоміжні функції для sumToWords
static const vector<string> units = {
    "", "одна", "дві", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять"
};

static const vector<string> units_fem = {
    "", "одна", "дві", "три", "чотири", "п'ять", "шість", "сім", "вісім", "дев'ять"
};

static const vector<string> teens = {
    "десять", "одинадцять", "дванадцять", "тринадцять", "чотирнадцять",
    "п'ятнадцять", "шістнадцять", "сімнадцять", "вісімнадцять", "дев'ятнадцять"
};

static const vector<string> tens = {
    "", "", "двадцять", "тридцять", "сорок", "п'ятдесят", "шістдесят", "сімдесят", "вісімдесят", "дев'яносто"
};

static const vector<string> hundreds = {
    "", "сто", "двісті", "триста", "чотириста", "п'ятсот", "шістсот", "сімсот", "вісімсот", "дев'ятьсот"
};

string threeDigitToWords(int n, bool feminine) {
    string res;
    if (n == 0) return "";

    int h = n / 100;
    int t = (n / 10) % 10;
    int u = n % 10;

    if (h > 0) {
        if (!res.empty()) res += " ";
        res += hundreds[h];
    }

    if (t == 1) {
        if (!res.empty()) res += " ";
        res += teens[u];
    }
    else {
        if (t > 1) {
            if (!res.empty()) res += " ";
            res += tens[t];
        }
        if (u > 0) {
            if (!res.empty()) res += " ";
            res += (feminine ? units_fem[u] : units[u]);
        }
    }
    return res;
}

// Визначає правильну форму слова "гривня" залежно від числа
string hryvniaForm(int n) {
    int last2 = n % 100;
    int last = n % 10;
    if (last2 >= 11 && last2 <= 14) return "гривень";
    if (last == 1) return "гривня";
    if (last >= 2 && last <= 4) return "гривнi";
    return "гривень";
}

// Форма для "тисяча/тисячі/тисяч"
string thousandForm(int n) {
    int last2 = n % 100;
    int last = n % 10;
    if (last2 >= 11 && last2 <= 14) return "тисяч";
    if (last == 1) return "тисяча";
    if (last >= 2 && last <= 4) return "тисячі";
    return "тисяч";
}

//основна функція
string Account::sumToWords() {
    long long n = static_cast<long long>(balance); // беремо цілу частину
    if (n < 0) return "мiнус " + sumToWords(); // не очікується негатив, але на випадок

    if (n == 0) return "нуль гривень";

    string result;

    int millions = static_cast<int>(n / 1000000); // на випадок розширення
    int thousands = static_cast<int>((n / 1000) % 1000);
    int rem = static_cast<int>(n % 1000);

    if (millions > 0) {
        // обробка мільйонів
        result += threeDigitToWords(millions, false) + " ";
        // форма мільйонів - просто мільйон мільйони мільйонів
        int last2 = millions % 100;
        int last = millions % 10;
        if (last2 >= 11 && last2 <= 14) result += "мiльйонiв";
        else if (last == 1) result += "мiльйон";
        else if (last >= 2 && last <= 4) result += "мiльйони";
        else result += "мiльйонiв";
    }

    if (thousands > 0) {
        if (!result.empty()) result += " ";
        // тисячі
        result += threeDigitToWords(thousands, true) + " ";
        result += thousandForm(thousands);
    }

    if (rem > 0) {
        if (!result.empty()) result += " ";
        result += threeDigitToWords(rem, false);
    }

    // додаємо слово гривня у потрібній формі
    result += " " + hryvniaForm(static_cast<int>(n));

    return result;
}
