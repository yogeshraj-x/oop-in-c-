// Assignment 1, Task 11. C++17. Money is in paise.
#include <array>
#include <chrono>
#include <cstdio>
#include <stdexcept>
using Money = long long;
enum class Vehicle { TwoWheeler, Car, Bus };
struct Session { Vehicle vehicle; int hour, minutes; };
class Tariff {
    static constexpr std::array<Money,3> rates{1500,3000,6000};
public:
    static Money quote(Session s) {
        if (s.hour<0 || s.hour>=24 || s.minutes<=0)
            throw std::invalid_argument("invalid entry");
        const auto base = rates.at(static_cast<size_t>(s.vehicle))
                        * ((s.minutes+59LL)/60);
        const bool peak = (s.hour>=9 && s.hour<11) || (s.hour>=18 && s.hour<21);
        return peak ? base+base/4 : base;
    }
};
class Wallet {
    static constexpr Money reserve=10000;
    Money balance;
public:
    explicit Wallet(Money p):balance(p) {
        if (p<0) throw std::invalid_argument("negative balance");
    }
    bool debit(Money fee) {
        if (fee<0 || balance<reserve || fee>balance-reserve) return false;
        balance-=fee;
        return true;
    }
    Money remaining() const {return balance;}
};
int main() {
    using V=Vehicle;
    const Session sample[]={{V::TwoWheeler,9,60},{V::Car,11,61},
        {V::Bus,18,60},{V::Bus,21,60},{V::Car,10,61}};
    const Money expected[]={1875,6000,7500,6000,7500};
    for (int i=0;i<5;++i) {
        Money fee=Tariff::quote(sample[i]);
        Wallet exact(10000+expected[i]), shortByOne(9999+expected[i]);
        if (fee!=expected[i] || !exact.debit(fee) || exact.remaining()!=10000 ||
            shortByOne.debit(fee) || shortByOne.remaining()!=9999+expected[i]) return 1;
    }
    std::puts("Five fee checks and ten wallet checks passed.");
    for (int n : {2000,100000,1500000}) {
        auto start=std::chrono::steady_clock::now();
        Money total=0;
        for (int i=0;i<n;++i) {
            Wallet w(20000);
            if (!w.debit(Tariff::quote(sample[i%5]))) return 2;
            total+=20000-w.remaining();
        }
        auto elapsed=std::chrono::steady_clock::now()-start;
        if (total!=28875LL*(n/5)) return 3;
        std::printf("%d sessions: %lld paise, %lld us\n",n,total,
            (long long)std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count());
    }
}
/*
Recommendation and evidence (MSVC x64, /O2, one local run)
Use the enum and checked, centralized rate table instead of repeating rates
at each gate. Session holds inputs. Tariff quotes without debiting. Only
Wallet can change its balance. Integer division rounds duration up after
widening to 64 bits. Each present rate divides by 4 exactly. Use local
24-hour entry time and half-open peak windows, even if the stay crosses one.

The five Task 9 cases cover both peak starts and both excluded ends.
The car at 11:00 for 61 minutes costs 6000, not 7500. Each test allowed
exactly 10000 left and rejected one paisa less without changing the wallet.
Five fee checks and ten wallet checks passed.

Sessions       Expected and observed paise     Elapsed microseconds
    2,000                11,550,000                     17
  100,000               577,500,000                   1316
1,500,000             8,662,500,000                  10889
One five-session cycle totals 28875 paise. The city total exceeds signed
32-bit range. A 64-bit sum suffices for this workload. At today's maximum
7500 paise per charged hour, even 1.5 million 24-hour stays total only
270 billion paise. For unbounded durations check the aggregate before adding.
Work is O(n) for n sessions, with O(1) extra memory for fixed rates.
This measures a repeating in-memory workload, excluding network, storage
and concurrent debits. Real gates need atomic, idempotent wallet transactions.

For a fixed revision, update the table once, test the boundaries and
exactness, rebuild and roll out the same version to every gate. If rates
change often, parse z fixed-width rates at startup in O(z) time and O(z)
space, validate IDs and ranges, and activate one version atomically. Keep
the entry tariff version for open sessions. Dense indexed lookup stays
O(1). This removes a rebuild per price change but still needs config
distribution, rollback and startup validation. Reject rates that produce
fractional paise until the city specifies a rounding rule.
*/
