#include <vector>
#include <string>
#include <gtest/gtest.h>


enum class Side{ Invalid, Buy, Sell };

struct Order {
    uint64_t id{};
    Side side{};
    std::string Symbol{};
    uint64_t price{};
    uint64_t quantity{};
};

class OrderRepository {
    void insert(Order order){
        // check the order id the entire orders 
        // 
        orders.emplace_back(order);
    }

    Order find(uint64_t order_id){}

    std::vector<Order> all(){}


    private:
        std::vector<Order> orders;
};
