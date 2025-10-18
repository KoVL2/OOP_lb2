#include <iostream>
#include <windows.h>
#include "account.h"
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "ukr");

    Account acc;
    // Початкове створення рахунку
    acc.Init("Іваненко", "UA1234567890", 5.0, 10000);

    cout << "=== БАНКІВСЬКИЙ РАХУНОК ===" << endl;
    acc.Display();

    int choice;
    do {
        cout << "\n========= МЕНЮ =========" << endl;
        cout << "1. Змінити власника рахунку" << endl;
        cout << "2. Зняти гроші з рахунку" << endl;
        cout << "3. Покласти гроші на рахунок" << endl;
        cout << "4. Нарахувати відсотки" << endl;
        cout << "5. Перевести суму в долари" << endl;
        cout << "6. Перевести суму в євро" << endl;
        cout << "7. Вивести суму прописом" << endl;
        cout << "8. Показати поточну інформацію" << endl;
        cout << "0. Вихід" << endl;
        cout << "=========================" << endl;
        cout << "Оберіть дію: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string newOwner;
            cout << "Введіть нове прізвище власника: ";
            cin >> newOwner;
            acc.changeOwner(newOwner);
            break;
        }
        case 2: {
            double sum;
            cout << "Введіть суму для зняття: ";
            cin >> sum;
            acc.withdraw(sum);
            break;
        }
        case 3: {
            double sum;
            cout << "Введіть суму для поповнення: ";
            cin >> sum;
            acc.deposit(sum);
            break;
        }
        case 4:
            acc.addInterest();
            break;
        case 5:
            cout << "Баланс у доларах: " << acc.toUSD() << " $" << endl;
            break;
        case 6:
            cout << "Баланс у євро: " << acc.toEUR() << " €" << endl;
            break;
        case 7:
            cout << "Сума прописом: " << acc.sumToWords() << endl;
            break;
        case 8:
            acc.Display();
            break;
        case 0:
            cout << "Вихід із програми..." << endl;
            break;
        default:
            cout << "Невірний вибір!" << endl;
        }
    } while (choice != 0);

    return 0;
}
