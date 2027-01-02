// DSA0119, Assignment 2, Task 3. Prices are in paise.
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

constexpr int N = 4;

// Return the first maximum on a tie. A missing price has no valid index.
int priciestIndex(const int prices[], int n) {
    if (!prices || n <= 0) return -1;
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (prices[i] > prices[best]) best = i;
    return best;
}

int& priciest(int prices[], int n) {
    int i = priciestIndex(prices, n);
    if (i < 0) throw std::invalid_argument("No price to reference");
    return prices[i];
}

int* priciestPtr(int prices[], int n) {
    int i = priciestIndex(prices, n);
    return i < 0 ? nullptr : &prices[i];
}

#ifdef SHOW_WARNING
// Compile only with /DSHOW_WARNING /c for the diagnostic. Never call this.
int& unsafePrice() {
    int local = 12000;
    return local;
}
#endif

int main() {
    int prices[N] = {4500, 12000, 8000, 6000};
    priciest(prices, N) -= 1000;
    for (int p : prices) std::cout << p << ' ';
    std::cout << '\n';
    assert(prices[1] == 11000);

    int a[N] = {4500, 12000, 8000, 6000};
    int i = priciestIndex(a, N);
    if (i >= 0) a[i] -= 1000;

    int b[N] = {4500, 12000, 8000, 6000};
    if (int* p = priciestPtr(b, N)) *p -= 1000;
    for (int k = 0; k < N; ++k)
        assert(a[k] == prices[k] && b[k] == prices[k]);

    int tied[] = {8000, 8000};
    assert(&priciest(tied, 2) == &tied[0]);
    assert(priciestPtr(tied, 1) == tied);
    assert(priciestIndex(nullptr, 0) == -1);
    assert(priciestPtr(nullptr, 0) == nullptr);
    try { (void)priciest(tied, 0); return 1; }
    catch (const std::invalid_argument&) {}

    // Hold only the index across a forced reallocation and an append.
    std::vector<int> v{4500, 12000, 8000, 6000};
    int saved = priciestIndex(v.data(), static_cast<int>(v.size()));
    v.reserve(v.capacity() + 1);
    v.push_back(15000);
    if (saved >= 0) v.at(saved) -= 1000;
    assert(v.at(1) == 11000 && v.back() == 15000);
    assert(priciestIndex(v.data(), static_cast<int>(v.size())) == 4);
}

/*
Observed output with MSVC, C++17, x64
4500 11000 8000 6000

The scan selects index 1. Returning prices[1] as int& makes the call
an lvalue naming the original element, so -= writes 12000 - 1000 into
that element. A const int& can read the same price but cannot change
it through the alias. Returning int gives an independent snapshot.
Both types of reference require the original element to stay alive.

Diagnostic from a separate compile-only test
cl /std:c++17 /W4 /EHsc /DSHOW_WARNING /c CO2_Task3.cpp
CO2_Task3.cpp(33) : warning C4172: returning address of local variable or temporary : local

The local variable in unsafePrice dies when the function returns.
Reading or writing the dangling result has undefined behaviour even
if its old bytes appear unchanged. The test compiles this function
without ever invoking it. In priciest, only the index is local.
The returned element belongs to the caller's array.

Each alternative makes n - 1 comparisons for n positive, takes O(n)
time and uses O(1) extra space. The index and pointer callers shown
above check -1 and nullptr. The reference version throws for no item.
All three select the first maximum when prices tie.

Vector growth can move the elements to a new allocation, invalidating
both old pointers and old references. In the test, reserve forces
that move. The stored index 1 still selects the original item after
an append, but the new 15000 item at index 4 is now the maximum.
Use an index with at() for the original item in an append-only order.
Recompute the maximum just before applying a costliest-item offer.
Insertion, erasure or sorting may change which item an index denotes.
For those operations, retain a stable item ID and look it up again.
For a 20-item mobile order the new scan costs at most 19 comparisons.
Reserving 20 places helps with growth but cannot preserve identity
through sorting. Discount eligibility and daily tokens belong outside
this selection function.
*/
