#include <iostream>
using namespace std;

int main() {

    // Assignment 1 - Task 1
    // City Smart Parking Wallet System

    int type, hour, minute, duration;
    long long balance, fee, rate, hours;

    // Hourly rates in paise
    const int twoWheelerRate = 1500;
    const int carRate = 3000;
    const int busRate = 6000;
    const int minimumBalance = 10000;

    cout << "1. Two Wheeler\n";
    cout << "2. Car\n";
    cout << "3. Bus\n";

    cout << "Enter vehicle type: ";
    cin >> type;

    cout << "Enter entry hour (0-23): ";
    cin >> hour;

    cout << "Enter entry minute (0-59): ";
    cin >> minute;

    cout << "Enter parking duration in minutes: ";
    cin >> duration;

    cout << "Enter wallet balance in rupees: ";
    cin >> balance;

    if (!cin || type < 1 || type > 3 ||
        hour < 0 || hour > 23 ||
        minute < 0 || minute > 59 ||
        duration < 0 || balance < 0) {

        cout << "Invalid input\n";
        return 0;
    }

    if (type == 1) {
        rate = twoWheelerRate;
    }
    else if (type == 2) {
        rate = carRate;
    }
    else {
        rate = busRate;
    }

    // Round up to the next hour
    hours = duration / 60;

    if (duration % 60 != 0) {
        hours++;
    }

    fee = hours * rate;

    // Add 25% surcharge during peak entry hours
    if ((hour >= 9 && hour < 11) ||
        (hour >= 18 && hour < 21)) {

        fee = fee + fee / 4;
    }

    cout << "Parking fee: Rs " << fee / 100 << ".";

    if (fee % 100 < 10) {
        cout << "0";
    }

    cout << fee % 100 << endl;

    // Convert balance to paise
    balance = balance * 100;

    // Check minimum balance before deduction
    if (balance >= fee && balance - fee >= minimumBalance) {
        balance = balance - fee;
        cout << "Exit allowed\n";
    }
    else {
        cout << "Exit denied\n";
    }

    cout << "Wallet balance: Rs " << balance / 100 << ".";

    if (balance % 100 < 10) {
        cout << "0";
    }

    cout << balance % 100 << endl;

    return 0;
}
