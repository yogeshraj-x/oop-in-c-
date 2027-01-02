// Task 2 - Use Tokens, Keywords, Identifiers and Constants Correctly

#include <iostream>
using namespace std;

int main() {

    const int twoWheelerRate = 1500;
    const int carRate = 3000;
    const int busRate = 6000;

    const int minimumBalance = 10000;
    const int surcharge = 25;
    const int minutesPerHour = 60;

    const int morningStart = 9;
    const int morningEnd = 11;
    const int eveningStart = 18;
    const int eveningEnd = 21;

    int type, hour, minutes;
    int rate = 0;
    long long hours, fee, balance;

    cout << "1. Two Wheeler\n";
    cout << "2. Car\n";
    cout << "3. Bus\n";

    cout << "Enter vehicle type: ";
    cin >> type;

    cout << "Enter entry hour (0-23): ";
    cin >> hour;

    cout << "Enter duration in minutes: ";
    cin >> minutes;

    cout << "Enter wallet balance in rupees: ";
    cin >> balance;

    if (!cin || type < 1 || type > 3 ||
        hour < 0 || hour > 23 ||
        minutes < 0 || balance < 0) {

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

    hours = minutes / minutesPerHour;

    if (minutes % minutesPerHour != 0) {
        hours++;
    }

    fee = hours * rate;

    if ((hour >= morningStart && hour < morningEnd) ||
        (hour >= eveningStart && hour < eveningEnd)) {

        fee = fee + fee * surcharge / 100;
    }

    cout << "Parking fee: Rs " << fee / 100 << ".";

    if (fee % 100 < 10) {
        cout << "0";
    }

    cout << fee % 100 << endl;

    balance = balance * 100;

    if (balance >= fee && balance - fee >= minimumBalance) {
        balance = balance - fee;
        cout << "Exit allowed\n";
    }
    else {
        cout << "Exit denied\n";
    }

    cout << "Wallet balance: Rs " << balance / 100 << ".";

    if (balance % 100 < 10) {
        
