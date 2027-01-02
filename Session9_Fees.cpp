// DSA0119, Session 9. Compute a student's outstanding fee in whole rupees.
// The scholarship applies to tuition alone. Lab and exam fees are fixed.
#include <cassert>
#include <iostream>
#include <stdexcept>

using Rupees = long long;

Rupees checkedAmount(Rupees value) {
    if (value < 0 || value > 1000000000)
        throw std::invalid_argument("Fee outside permitted range");
    return value;
}

Rupees tuitionAfterScholarship(Rupees tuition, int percent) {
    if (percent < 0 || percent > 100)
        throw std::invalid_argument("Scholarship must be 0 to 100 percent");
    return (checkedAmount(tuition) * (100 - percent) + 50) / 100;
}

Rupees totalFee(Rupees tuitionDue, Rupees lab, Rupees exam) {
    return checkedAmount(tuitionDue) + checkedAmount(lab) + checkedAmount(exam);
}

Rupees outstanding(Rupees total, Rupees paid) {
    // A negative balance represents a credit.
    return total - checkedAmount(paid);
}

int main() {
    Rupees tuition = tuitionAfterScholarship(50000, 10);
    Rupees total = totalFee(tuition, 3000, 2000);
    Rupees due = outstanding(total, 12000);
    std::cout << "Tuition after scholarship = Rs " << tuition << '\n'
              << "Total including lab and exam = Rs " << total << '\n'
              << "Outstanding = Rs " << due << '\n';
    assert(tuition == 45000 && total == 50000 && due == 38000);
    assert(tuitionAfterScholarship(50000, 100) == 0);
    assert(outstanding(total, 51000) == -1000);
    assert(outstanding(total, total) == 0);
}

// 50000 less 10% leaves 45000. Adding 3000 and 2000 gives 50000.
// Subtracting the 12000 already paid leaves 38000 due.
