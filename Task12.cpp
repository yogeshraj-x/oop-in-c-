// Assignment 1, Task 12. C++17. Money is in paise.
#include <array>
#include <chrono>
#include <cstdio>
#include <stdexcept>
using Money = long long;
enum class Vehicle { TwoWheeler, Car, Bus, EV };
struct Session { Vehicle vehicle; int hour, minutes, lot, month; bool weekend; };
// month is a validated year-month key supplied by the entry system.
class Permit {
    int lot, month;
public:
    Permit(int l,int m):lot(l),month(m) {}
    bool covers(const Session& s) const {
        return lot==s.lot && month==s.month;
    }
};
class Tariff {
    static constexpr std::array<Money,4> rates{1500,3000,6000,2000};
public:
    static Money quote(const Session& s,const Permit* permit=nullptr) {
        if (s.hour<0 || s.hour>=24 || s.minutes<=0 || s.lot<=0 || s.month<=0)
            throw std::invalid_argument("invalid entry");
        const auto base = rates.at(static_cast<size_t>(s.vehicle))
                        * ((s.minutes+59LL)/60);
        if (permit && permit->covers(s)) return 0;
        if (s.weekend) return (base/100)*85;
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
int main(){
    using V=Vehicle;
    const Permit pass(1,202612);
    struct Case {Session s; const Permit* p; Money fee,balance; bool ok;};
    const Case tests[]={
      {{V::EV,18,240,1,202612,false},&pass,0,10000,true},
      {{V::EV,9,61,1,202612,false},nullptr,5000,15000,true},
      {{V::EV,9,61,1,202612,true},nullptr,3400,13400,true},
      {{V::Car,18,60,1,202612,true},nullptr,2550,12549,false},
      {{V::Bus,21,60,1,202612,false},nullptr,6000,16000,true},
      {{V::TwoWheeler,11,1,1,202612,true},nullptr,1275,11275,true},
      {{V::EV,18,240,1,202612,true},&pass,0,10000,true},
      {{V::EV,18,240,2,202612,false},&pass,10000,20000,true},
      {{V::EV,18,240,1,202701,false},&pass,10000,20000,true},
      {{V::Car,10,60,1,202612,false},&pass,0,9999,false},
      {{V::Car,11,61,1,202612,false},nullptr,6000,16000,true}
    };
    for (const auto& t:tests) {
        Wallet w(t.balance);
        auto fee=Tariff::quote(t.s,t.p);
        bool ok=w.debit(fee);
        std::printf("Fee %lld, exit %s, balance %lld\n",fee,ok?"yes":"no",w.remaining());
        if (fee!=t.fee || ok!=t.ok || w.remaining()!=t.balance-(ok?fee:0)) return 1;
    }
    std::puts("11/11 tests passed");
}
/*
A. Impact: Add EV to Vehicle and 2000 to the paise table. Replace the old
rate switch and unconditional peak adjustment with a rule order. Session
needs lot, entry month and weekend status. Permit records the chosen lot
and valid month. The caller authenticates ownership and derives calendar
fields from local entry time. Wallet still enforces the 10000-paise floor.

B. Evaluation: Task 9's switch rejects EV. Adding one case fixes the
vehicle lookup but not the tariff. A Saturday car at 18:00 for 60 minutes
would cost 3750 rather than 2550. A valid permit would still be charged.
The wallet needs only the final fee, so it can already debit zero.

C. Decision: MODIFY. Keep the validated wallet, duration ceiling and
weekday windows. A matching pass wins, otherwise weekend replaces peak,
otherwise use the weekday rule. Every base is a multiple of 100 paise so
division before multiplication here is exact. Assume the exit reserve
still applies to a free stay. A pass has no trip counter.

D. Evidence: The same 61-minute EV stay costs 5000 at weekday peak but
3400 on Saturday, never 4250. A matching pass costs zero. Changing only
the lot or month from a covered weekday EV visit restores normal billing.
One paisa below the required balance prevents exit without a debit.
The table and single permit check take constant time and space. Additional
policies will need explicit priority tests. For overlapping permits use
a lookup by customer, lot and month outside the pricing function.
*/
