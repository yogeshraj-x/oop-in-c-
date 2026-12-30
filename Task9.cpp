// Task 9 - Table-driven tests of the parking gate. Amounts in paise.
#include <cstdio>
#include <limits>
#include <charconv>
#include <cstring>

using Money = long long;
struct Test {
    char vehicle;
    const char* hour;
    int minutes;
    Money balance, recharge, expectedFee, expectedBalance;
    bool allowed;
};
struct Result { Money fee, balance; bool allowed; };

Result gate(const Test& t) {
    constexpr Money minimum = 10000;
    Result invalid{-1,t.balance,false};
    int h = 0;
    const char* end = t.hour + std::strlen(t.hour);
    auto parsed = std::from_chars(t.hour,end,h);
    if (parsed.ec != std::errc{} || parsed.ptr != end || h < 0 || h > 23 ||
        t.minutes <= 0 || t.balance < 0 || t.recharge < 0 ||
        t.recharge > std::numeric_limits<Money>::max()-t.balance) return invalid;
    Money rate;
    switch (t.vehicle) {
        case 'T': rate=1500; break;
        case 'C': rate=3000; break;
        case 'B': rate=6000; break;
        default: return invalid;
    }
    Money balance = t.balance+t.recharge;
    Money fee = rate*((t.minutes+59LL)/60);
    if ((h>=9 && h<11) || (h>=18 && h<21)) fee += fee/4;
    bool allowed = balance>=minimum && fee<=balance-minimum;
    return {fee, allowed ? balance-fee : balance, allowed};
}
int main() {
    Test cases[] = {
        // type hour minutes balance recharge expected fee, final balance, exit
        {'T',"9", 60,11875,0,1875,10000,true},
        {'C',"11",61,16000,0,6000,10000,true},
        {'B',"18",60,17500,0,7500,10000,true},
        {'B',"21",60,16000,0,6000,10000,true},
        {'C',"10",61,17000,500,7500,10000,true},
        {'T',"8", 60,11500,0,1500,10000,true},
        {'C',"9",60,13749,0,3750,13749,false},
        {'X',"9",60,20000,0,-1,20000,false},
        {'T',"9",60,20000,-1,-1,20000,false},
        {'C',"abc",60,20000,0,-1,20000,false},
        {'C',"24",60,20000,0,-1,20000,false},
        {'B',"17",0,20000,0,-1,20000,false}
    };
    int i=0, failures=0;
    Money total=0;
    std::puts("Case   Expected fee/balance/exit   Actual fee/balance/exit");
    for (const auto& t : cases) {
        Result r=gate(t);
        bool ok=r.fee==t.expectedFee && r.balance==t.expectedBalance && r.allowed==t.allowed;
        if (++i<=5 && r.allowed) total+=r.fee;
        std::printf("%2d     %5lld/%5lld/%d             %5lld/%5lld/%d  %s\n",
          i,t.expectedFee,t.expectedBalance,t.allowed,r.fee,r.balance,r.allowed,ok?"PASS":"FAIL");
        if (!ok) ++failures;
    }
    // By hand: 18.75 + 60 + 75 + 60 + 75 = Rs 288.75
    std::printf("First five: expected 28875, actual %lld paise\n",total);
    return failures || total!=28875;
}
// A table needs O(t) space for t fixed-size rows and O(1) working space.
// Both approaches take O(t) time for bounded inputs. A new boundary adds
// a row, whereas separate checks duplicate setup and comparison code.
