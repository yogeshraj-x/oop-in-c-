// DSA0119, Session 10. Compare two deposits of Rs 200 on a Rs 1000 balance.
#include <cassert>
#include <iostream>

void depositByValue(int balance, int amount) {
    balance += amount;
    std::cout << "Inside value call = " << balance << '\n';
}

void depositByReference(int& balance, int amount) {
    balance += amount;
    std::cout << "Inside reference call = " << balance << '\n';
}

int main() {
    int balance = 1000;
    depositByValue(balance, 200);
    std::cout << "After value call = " << balance << '\n';
    assert(balance == 1000);
    depositByReference(balance, 200);
    std::cout << "After reference call = " << balance << '\n';
    assert(balance == 1200);
}

/*
Inside value call = 1200
After value call = 1000
Inside reference call = 1200
After reference call = 1200

Both functions add the same amount. The first adds to a copy, which
disappears on return. In depositByReference, balance aliases the caller's
variable, so the caller keeps the deposit.
*/
