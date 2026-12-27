// Assignment 1 - Task 4 (Implicit Conversions)

#include <iostream>
using namespace std;

int main() {

    int a = 17, b = 5;

    double c = a / b;
    double d = a / static_cast<double>(b);

    cout << c << " " << d << endl;

    // Integer division gives 3, then converts to double.
    // Casting b to double gives 3.4.

    char ch = 'D' - 1;

    cout << ch << " " << ch + 2 << endl;

    // 'D' becomes an integer during subtraction.
    // On ASCII systems, the output is C 69.

    bool flag = -3;

    cout << flag << " " << boolalpha << flag << endl;

    // Any non-zero integer converts to true.
    // Output is 1 true.

    unsigned int u = 10;
    int s = -5;

    cout << (s < u ? "s < u" : "s >= u") << endl;

    // s converts to unsigned int during comparison.
    // Output is s >= u.
    // This comparison may produce a compiler warning.

    // Narrowing conversion
    double price = 15.75;
    int wholePrice = price;

    cout << wholePrice << endl;

    // Output is 15 because the decimal part is removed.

    // Brace initialisation prevents narrowing.
    // int test{15.75}; // Compiler error

    // Explicit conversion
    int convertedPrice = static_cast<int>(price);

    cout << convertedPrice << endl;

    // Output is 15.
    // static_cast clearly shows the conversion.

    // Correct signed comparison
    if (s < 0 || static_cast<unsigned int>(s) < u) {
        cout << "s < u" << endl;
    }
    else {
        cout << "s >= u" << endl;
    }

    /*
    Predicted Output:

    3 3.4
    C 69
    1 true
    s >= u
    15
    15
    s < u

    Complexity:

    static_cast usually does not increase memory or running time.
    Brace initialisation catches narrowing errors during compilation.
    Explicit casts make conversions easier to understand.
    */

    return 0;
}
