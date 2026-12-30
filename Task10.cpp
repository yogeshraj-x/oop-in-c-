// Task 10 - Measured totals using the same five valid sessions as Task 9
#include <cstdio>
#include <limits>
int main() {
    constexpr int amounts[]={1875,6000,7500,6000,7500};
    constexpr int sizes[]={2000,100000,1500000};
    for (int count : sizes) {
        long long paise=0;
        double rupees=0;
        int small=0, firstOverflow=0;
        for (int i=0;i<count;++i) {
            int fee=amounts[i%5];
            paise+=fee;
            rupees+=fee/100.0;
            if (!firstOverflow) {
                if (small>std::numeric_limits<int>::max()-fee) firstOverflow=i+1;
                else small+=fee;
            }
        }
        long long expected=28875LL*(count/5);
        std::printf("%d expected %lld p, observed %lld p, Rs %.2f, difference %.2f p, first int overflow %d\n",
          count,expected,paise,rupees,rupees*100-paise,firstOverflow);
        if (paise!=expected || rupees*100!=paise) return 1;
    }
    std::printf("Bytes: int %zu, long long %zu, double %zu\n",sizeof(int),sizeof(long long),sizeof(double));
}
// The mean fee is 5775 paise. Multiplying by each count predicts the totals.
// All amounts here are multiples of Rs 0.25, exactly representable in binary.
// Arbitrary decimal fees such as Rs 0.01 can introduce rounding immediately.
// Binary64 loses unit resolution beyond 2^53 integer units. Signed 32-bit
// paise stops at 2147483647, signed 64-bit at 9223372036854775807.
// Check before addition because signed overflow has undefined behaviour.
// All three take O(1) time per addition and O(1) accumulator space.
// Measured with Zig C++ 0.13, C++17, -Wall -Wextra on Windows.
// Sessions   Expected paise   Actual paise   Double rupees   Difference (p)
// 2000             11550000       11550000       115500.00       0
// 100000          577500000      577500000      5775000.00       0
// 1500000        8662500000     8662500000     86625000.00       0
// The first unsafe 32-bit addition was session 371859. Zero indicates none.
// sizeof gave 4, 8 and 8 bytes respectively. No source warnings appeared.
// Initial toolchain build warnings concerned dllexport attributes added
// on redeclaration of unwind functions, unrelated to wallet arithmetic.
