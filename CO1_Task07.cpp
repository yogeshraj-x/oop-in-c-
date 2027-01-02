// Task 7 - Procedural and object-oriented parking wallets
#include <cstdio>
using Money = long long; // paise
constexpr Money reservePaise = 10000;

bool canPay(Money balance, Money fee) {
    return fee >= 0 && balance >= reservePaise && fee <= balance - reservePaise;
}
bool deduct(Money& balance, Money fee) {
    if (!canPay(balance, fee)) return false;
    balance -= fee;
    return true;
}

class Wallet {
    Money balance;
public:
    explicit Wallet(Money initial) : balance(initial < 0 ? 0 : initial) {}
    Money remaining() const { return balance; }
    bool canPay(Money fee) const { return ::canPay(balance, fee); }
    bool deduct(Money fee) {
        if (!canPay(fee)) return false;
        balance -= fee;
        return true;
    }
};

int main() {
    Money balance = 13750;
    Wallet wallet(balance);
    Money fees[] = {3750, 1, -1};
    for (Money fee : fees) {
        bool a = deduct(balance, fee), b = wallet.deduct(fee);
        std::printf("Fee %lld: procedural %d (%lld), wallet %d (%lld)\n",
                    fee, a, balance, b, wallet.remaining());
        if (a != b || a != (fee == 3750) || balance != 10000 || wallet.remaining() != balance)
            return 1;
    }
}
// Both versions share a minimum and a predicate, so one constant changes.
// A caller can bypass the free function and write balance = -1. The class
// prevents this by making deduction the only debit path. A public field
// would lose that protection without changing O(1) time or O(1) space.
// Testing the available amount before subtracting avoids signed underflow.
