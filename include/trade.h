#include<memory>
#include<print>

struct Trade {
    int id;
    int quantity;
    uint64_t price;

    Trade(int id, int quantity, uint64_t price)
    : id{id}
    , quantity{quantity}
    , price{price} {
        std::println("Object constructed");
    }

    Trade(){
        std::println("Default constructor");
    };

    ~Trade(){
        std::println("Destruction");

    }
    void print(){
        std::println("ID= {} PRICE= {} QUANTITY= {}", id, price, quantity);
    }
};

// RAII: ressource acquisition is initialization
template<typename T>
struct TradePtr {
    public:
    TradePtr(int id, int quantity, uint64_t price){
        trade = new T(id, quantity, price);
    }
    ~TradePtr(){
        delete trade;
    }
    private:
    T* trade;
};

using SharedTrade = std::shared_ptr<Trade>;