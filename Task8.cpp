// Task 8 - Safe entry and a parking receipt
#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>
using namespace std;

bool readNumber(const char* prompt, long long lo, long long hi, long long& n) {
    for (;;) {
        cout << prompt;
        cin >> n;
        if (cin.fail()) {
            if (cin.bad() || cin.eof()) return false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            bool clean = true;
            char c;
            while (cin.get(c) && c != '\n')
                if (!isspace(static_cast<unsigned char>(c))) clean = false;
            if (clean && n >= lo && n <= hi) return true;
        }
        cout << "Invalid integer. Please retry.\n";
    }
}
void money(const char* label, long long paise) {
    cout << left << setw(16) << label << right << "Rs " << setw(9) << paise / 100
         << '.' << setfill('0') << setw(2) << paise % 100 << setfill(' ') << '\n';
}
int main() {
    long long vehicle, hour, minutes, balance;
    if (!readNumber("Bike 1, car 2, bus 3: ",1,3,vehicle) ||
        !readNumber("Entry hour: ",0,23,hour) ||
        !readNumber("Minutes: ",1,2147483647,minutes) ||
        !readNumber("Balance in paise: ",0,numeric_limits<long long>::max(),balance)) return 1;
    constexpr int rates[] = {1500,3000,6000};
    bool peak = (hour >= 9 && hour < 11) || (hour >= 18 && hour < 21);
    long long fee = rates[vehicle-1] * ((minutes+59)/60);
    if (peak) fee += fee/4;
    bool allow = balance >= 10000 && fee <= balance-10000;
    cout << "\nPARKING REPORT\n";
    money("Starting wallet",balance);
    money("Fee quoted",fee);
    money("Balance",allow ? balance-fee : balance);
    cout << (allow ? "Exit allowed" : "Recharge required") << '\n';
}
// Input lines: 2, abc, 9, 61, 17500. The invalid hour is discarded,
// then the report shows Rs 175.00, Rs 75.00 and Rs 100.00.
// Both approaches scan O(L) characters. Streaming uses O(1) extra space.
// getline + stoi needs O(L) buffer space but isolates a bad line. Catch
// invalid_argument and out_of_range and check the parsed length for junk.
// Use stoll for a wallet that may exceed the int range.
