// Assignment 1 - Task 3 - Data Types and Compatibility

#include <iostream>
#include <climits>
#include <iomanip>
using namespace std;

int main() {

    int twoWheelerRate = 1500;
    int carRate = 3000;
    int busRate = 6000;

    long long balance = 20000;
    int entryHour = 9;
    int entryMinute = 30;
    int duration = 75;
    int hours = duration / 60;

    if (duration % 60 != 0) {
        hours++;
    }

    long long fee = hours * carRate;

    if ((entryHour >= 9 && entryHour < 11) ||
        (entryHour >= 18 && entryHour < 21)) {
        fee = fee + fee / 4;
    }

    int sessions = 1500000;
    long long dailyCollection = sessions * fee;

    cout << "Two Wheeler Rate: Rs " << twoWheelerRate / 100.0 << endl;
    cout << "Car Rate: Rs " << carRate / 100.0 << endl;
    cout << "Bus Rate: Rs " << busRate / 100.0 << endl;

    cout << "Entry Time: " << entryHour << ":" << entryMinute << endl;
    cout << "Hours Parked: " << hours << endl;
    cout << "Parking Fee: Rs " << fee / 100.0 << endl;

    if (balance >= fee && balance - fee >= 10000) {
        balance = balance - fee;
        cout << "Exit Allowed" << endl;
    }
    else {
        cout << "Exit Denied" << endl;
    }

    cout << "Balance: Rs " << balance / 100.0 << endl;
    cout << "Daily Collection: Rs " << dailyCollection / 100.0 << endl;

    cout << "\nSize of Data Types" << endl;
    cout << "int: " << sizeof(int) << " bytes" << endl;
    cout << "long long: " << sizeof(long long) << " bytes" << endl;
    cout << "float: " << sizeof(float) << " bytes" << endl;
    cout << "double: " << sizeof(double) << " bytes" << endl;
    cout << "bool: " << sizeof(bool) << " bytes" << endl;
    cout << "char: " << sizeof(char) << " bytes" << endl;

    cout << "\nInteger Limits" << endl;
    cout << "INT_MIN: " << INT_MIN << endl;
    cout << "INT_MAX: " << INT_MAX << endl;
    cout << "LLONG_MIN: " << LLONG_MIN << endl;
    cout << "LLONG_MAX: " << LLONG_MAX << endl;

    int a = 10;
    double b = 2.5;
    bool c = true;

    double result = a + b + c;

    cout << "\nMixed Type Expression: " << result << endl;

    double money = 0;

    for (int i = 0; i < 10; i++) {
        money = money + 0.1;
    }

    cout << setprecision(17);
    cout << "Double Addition: " << money << endl;

    int moneyInPaise = 0;

    for (int i = 0; i < 10; i++) {
        moneyInPaise = moneyInPaise + 10;
    }

    cout << "Integer Addition: Rs " << moneyInPaise / 100.0 << endl;

    long long total = 1500000LL * 300000;

    cout << "Total Collection in Paise: " << total << endl;

    if (total > INT_MAX) {
        cout << "Total exceeds int range" << endl;
    }

    return 0;
}
