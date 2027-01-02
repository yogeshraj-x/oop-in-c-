// DSA0119, Assignment 2, Task 2. All monetary amounts are in paise.
// Prediction for the supplied program, written before running it:
// 10 25 35
// 50 50
// A 10% discount on 15000 should leave the three caller balances
// at 15000, 13500 and 13500 respectively.
#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>
#include "Cafeteria.hpp"

void bump(int a, int& b, int* c) { a += 5; b += 5; *c += 5; }

// Round the final price to the nearest paisa, with ties rounded up.
// Splitting off whole hundreds keeps even LLONG_MAX in range.
long long discounted(long long bill, int percent) {
    if (bill < 0 || percent < 0 || percent > 100)
        throw std::invalid_argument("Invalid bill or discount");
    int keep = 100 - percent;
    return (bill / 100) * keep + ((bill % 100) * keep + 50) / 100;
}

void byValue(long long bill, int percent) {
    bill = discounted(bill, percent);
    std::cout << "Inside byValue = " << bill << '\n';
}

void byReference(long long& bill, int percent) {
    bill = discounted(bill, percent);
}

bool byPointer(long long* bill, int percent) {
    if (!bill) return false;
    *bill = discounted(*bill, percent);
    return true;
}

int main() {
    int x = 10, y = 20, z = 30;
    bump(x, y, &z);
    std::cout << x << ' ' << y << ' ' << z << '\n';
    int& r = y;
    r *= 2;
    std::cout << y << ' ' << r << '\n';
    assert(x == 10 && y == 50 && z == 35 && &r == &y);

    long long v = 15000, ref = v, ptr = v;
    byValue(v, 10);
    byReference(ref, 10);
    bool updated = byPointer(&ptr, 10);
    std::cout << "Caller (value, reference, pointer) = "
              << v << ' ' << ref << ' ' << ptr << '\n';
    std::cout << "Returned bill = " << discounted(v, 10) << '\n';
    std::cout << "Bytes (long long, Order, Order*) = "
              << sizeof(long long) << ' ' << sizeof(cafe::Order) << ' '
              << sizeof(cafe::Order*) << '\n';

    assert(updated && v == 15000 && ref == 13500 && ptr == ref);
    assert(!byPointer(nullptr, 10));
    assert(discounted(0, 50) == 0 && discounted(1, 50) == 1);
    assert(discounted(15000, 100) == 0);
    auto largest = std::numeric_limits<long long>::max();
    assert(discounted(largest, 0) == largest);
    for (int p : {-1, 101}) {
        try { byReference(ref, p); return 1; }
        catch (const std::invalid_argument&) { assert(ref == 13500); }
    }
    try { (void)discounted(-1, 10); return 2; }
    catch (const std::invalid_argument&) {}
}

/*
Observed output with MSVC, C++17, x64
10 25 35
50 50
Inside byValue = 13500
Caller (value, reference, pointer) = 15000 13500 13500
Returned bill = 13500
Bytes (long long, Order, Order*) = 8 56 8

The first two lines match the prediction. The parameter a starts as a
copy of x. It reaches 15 and disappears on return, leaving x at 10.
The reference b names y, so y becomes 25. The pointer c holds a copy
of z's address. Writing through *c changes z to 35. The new name r
refers to y itself. Doubling r changes that one object from 25 to 50.

The discount example explains why the stored bill stayed at 15000.
The value parameter is a separate object whose lifetime is local to
the call. Its storage might be a register or stack slot. A reference
binds to the original object and needs no second bill. A pointer is
a local address value, so assigning through it reaches the original.
Use a reference for a required in-place update, a const Order& to
read an existing order, and a checked pointer for an optional target.

On this build, sizeof gives the following object sizes. Each entry in
the final three columns is the payload copied for an lvalue argument
in the source model, excluding register or address transport.

Type          Size (bytes)   Value   Reference   Const reference
long long          8            8        0              0
cafe::Order       56           56        0              0

The five price fields occupy 40 bytes. The count, discount and padding
bring the total to 56 on this build. At 250000 calls that is 14000000
bytes of order payload by value. A pointer occupies 8 bytes here.
A reference may travel as an address, but sizeof on a reference gives
the referred object's size. Actual machine traffic depends on the ABI
and optimizations. Each method takes O(1) time and extra space for
these fixed sizes. Copying an order with n owned items can cost O(n).

For billing, prefer net = discounted(subtotal, percent). The original
subtotal remains available for the receipt. Recomputing from it does
not accidentally apply the same discount twice. Choose either a combo
or a student rate before this call, then apply GST to the returned net.
Changing the order capacity to 20 or issuing tokens per block and day
does not affect this function.
*/
