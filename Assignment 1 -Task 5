#include <iostream>
using namespace std;
int main() {
    int m = 4, n = 6;
    cout << m + n * 3 << " " << (m + n) * 3 << endl;
    int p = ++m + n--;
    cout << p << " " << m << " " << n << endl;
    cout << (m < n ? m : n) << " " << n * 3 % 4 << endl;
    cout << 17 / 4 << " " << 17 % 4 << " " << -17 / 4 << " " << -17 % 4 << endl;
    int total = 0;
    for (int i = 1; i < 20; i *= 3) {
        total += i;
    }
    cout << total << endl;
    int hour = 9;
    int minutes = 75;
    int rate = 3000;
    int hours = minutes / 60;
    if (minutes % 60 != 0) {
        hours++;
    }
    int fee = hours * rate;
    if ((hour >= 9 && hour < 11) || (hour >= 18 && hour < 21)) {
        fee += fee / 4;
    }
    cout << "Hours: " << hours << endl;
    cout << "Parking fee: Rs " << fee / 100.0 << endl;
    int balance = 20000;
    if (balance - fee >= 10000) {
        balance -= fee;
        cout << "Exit allowed" << endl;
    }
    else {
        cout << "Exit denied" << endl;
    }
    cout << "Remaining balance: Rs " << balance / 100.0 << endl;
    int x = 5;
    cout << x++ << endl;
    cout << ++x << endl;
    return 0;
}
