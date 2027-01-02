// Assignment 1 - Task 6 - Control Structures
#include <iostream>
#include <iomanip>
using namespace std;
enum class Vehicle { Bike, Car, Bus };
const int rate[] = {1500, 3000, 6000};
const int surcharge = 25;
const int minimumBalance = 10000;
long long fee(Vehicle v, int hours, bool peak) {
    long long amount = 0;
    if (hours < 0) return -1;
    switch (v) {
        case Vehicle::Bike:
            amount = rate[0];
            break;
        case Vehicle::Car:
            amount = rate[1];
            break;
        case Vehicle::Bus:
            amount = rate[2];
            break;
        default:
            return -1;
    }
    amount *= hours;
    if (peak) {
        amount += amount * surcharge / 100;
    }
    return amount;
}
bool canExit(long long balance, long long f) {
    return f >= 0 && balance >= f && balance - f >= minimumBalance;
}
void printRs(long long p) {
    cout << "Rs " << p / 100 << '.' << setw(2)
         << setfill('0') << p % 100 << setfill(' ');
}
int main() {
    long long balance = 30000;
    struct Session {
        Vehicle type;
        int hours;
        bool peak;
    };
    int hours[] = {2, 3, 2, 1, 1};
    int entryHour[] = {8, 9, 12, 11, 21};
    Vehicle type[] = {Vehicle::Bike, Vehicle::Car, Vehicle::Bus,
                      Vehicle::Car, Vehicle::Car};
    for (int i = 0; i < 5; i++) {
        bool peak = (entryHour[i] >= 9 && entryHour[i] < 11) ||
                    (entryHour[i] >= 18 && entryHour[i] < 21);
        Session s = {type[i], hours[i], peak};
        long long f = fee(s.type, s.hours, s.peak);
        if (f < 0) {
            continue;
        }
        if (canExit(balance, f)) {
            balance -= f;
            cout << "Fee ";
            printRs(f);
        }
        else {
            cout << "Denied (low balance)";
        }
        cout << " balance ";
        printRs(balance);
        cout << endl;
    }
    return 0;
}
