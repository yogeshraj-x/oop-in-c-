#include "Cafeteria.hpp"
#include "Cafeteria.hpp" // verify the include guard
#include <cstdio>
#include <stdexcept>
int main() {
    using namespace cafe;
    Order a,b;
    if (priciest(a)!=nullptr || !addItem(a,{10000}) ||
        !addItem(a,{5000}) || !addItem(b,{12000})) return 1;
    a.setDiscount(10);
    auto first=nextToken();
    auto second=nextToken();
    std::printf("Tokens %u %u, bills %lld %lld, highest item %lld\n",
        first,second,bill(a),bill(b),priciest(a)->price);
    if (first!=1 || second!=2 || bill(a)!=14175 || bill(b)!=12600 ||
        &costlier(a,b)!=&a || priciest(a)->price!=10000) return 2;
    for(int i=0;i<3;i++) if(!addItem(a,{1}))return 3;
    if(addItem(a,{1}))return 4;
    std::puts("Checks passed, including sixth item rejection");
}
namespace cafe {
void Order::setDiscount(unsigned percent){
    if(percent>100)throw std::invalid_argument("discount");
    discount=percent;
}
bool addItem(Order& order,const Item& item){
    if(order.used==order.items.size() || item.price<0 || item.price>1000000000LL)
        return false;
    order.items[order.used++]=item;
    return true;
}
Paise bill(const Order& order,unsigned gstPercent){
    if(gstPercent>100)throw std::invalid_argument("GST");
    Paise sum=0;
    for(std::size_t i=0;i<order.used;i++)sum+=order.items[i].price;
    Paise net=(sum*(100-order.discount)+50)/100;
    return net+(net*gstPercent+50)/100;
}
const Item* priciest(const Order& order){
    const Item* best=nullptr;
    for(std::size_t i=0;i<order.used;i++)
        if(!best || order.items[i].price>best->price) best=&order.items[i];
    return best;
}
unsigned nextToken(){
    static unsigned last=0;
    return ++last;
}
const Order& costlier(const Order& a,const Order& b){
    return bill(a)>=bill(b)?a:b;
}
}
/*
Assignment 2, Task 1 - Prototype the functions and plan the modules

A prototype tells the compiler the name, parameter types and return type.
The definition provides the body. In this example, main uses declarations
from Cafeteria.hpp before the definitions below it. In production I would
put the cafe namespace definitions in Billing.cpp, the token generator
in Tokens.cpp and keep the counter interface in main.cpp. Each includes
the guarded header. Include guards prevent repeat declarations of the
class and default argument within a translation unit.

The expression bill(a) uses the visible default of 5 at the call site.
Do not repeat it on the definition in the same scope. A single bill
taking an Order avoids the old ambiguous numeric overloads. GST and
small integer results are cheap values. Money uses integer paise. Apply
the stored discount before tax and round each to nearest paisa, ties up.
The price bound keeps the multiplications in range.

addItem takes a mutable Order reference so changes persist. Its read-only
Item argument is copied into the order only if valid. Its bool result
reports capacity or price failure. setDiscount changes the actual order
and returns void, rejecting invalid values with an exception.
bill reads by const reference and returns an independent amount.
priciest returns a pointer to a stored item or nullptr for an empty order.
costlier reads two orders by const reference and aliases the higher bill
(first on ties). Both borrowed results require live source objects.
nextToken returns a number by value. Its local static is private to this
function. This prototype assumes a single counter thread for one day.
Separate daily block sequences would require state keyed by block and day.

Alternative: Put Order and definitions before main in one file, defining
bill before costlier. Call overhead is O(1) either way. With n items,
bill and priciest scan O(n), costlier scans both orders, and addItem and
nextToken are O(1). Five items bound each scan. No prototype strategy
avoids the scans. Passing by reference avoids copying an order per call.
At 250000 bill calls that saves 250000 by-value order copies in the
source-level model. A shared header centralizes the interface. Update
the matching definition and affected callers and recompile dependents.
Duplicated declarations across files can drift. Mutually calling functions
cannot both appear first, so forward-declare at least one.

Negative test, no preceding declaration:
int main() { return nextToken() == 1 ? 0 : 1; }
unsigned nextToken() { return 1; }
MSVC result:
MissingPrototype.cpp(1): error C3861: 'nextToken': identifier not found
The compiler needs a declaration for name lookup before linking.
Adding unsigned nextToken(); above main fixes this test.

Positive test (C++17):
Tokens 1 2, bills 14175 12600, highest item 10000
Checks passed, including sixth item rejection
For A: 15000 less 10% = 13500, plus 675 GST = 14175 paise.
For B: 12000 plus 600 GST = 12600 paise. A costs more.
*/
