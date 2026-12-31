#ifndef ANNAPOORNA_BILLING_HPP
#define ANNAPOORNA_BILLING_HPP
#include <array>
#include <cstddef>
namespace cafe {
using Paise = long long;
struct Item { Paise price; };
class Order {
    std::array<Item,5> items{};
    std::size_t used=0;
    unsigned discount=0;
    friend bool addItem(Order&,const Item&);
    friend const Item* priciest(const Order&);
    friend Paise bill(const Order&,unsigned);
public:
    void setDiscount(unsigned percent);
};
bool addItem(Order& order,const Item& item);
Paise bill(const Order& order,unsigned gstPercent=5);
const Item* priciest(const Order& order);
unsigned nextToken();
const Order& costlier(const Order& a,const Order& b);
}
#endif
