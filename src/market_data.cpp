#include <vector>
#include <functional>
#include <map>
#include <string>
#include <print>
#include <gtest/gtest.h>


struct Quote {
    std::string symbol;
    uint64_t bid;
    uint64_t ask;
    uint64_t sequence;
};

class MarketData {
    public:

    [[nodiscard]]
    uint64_t subscribe(std::function<void(const Quote&)> callback){
        subscribers.insert({ counter, callback});
        counter++;
        return counter - 1;
    }

    void publish(Quote quote) {
        for (const auto& [ k, v ] : subscribers) {
            v(quote);
        }
    }

    void unsubscribe(const uint64_t& id) {
        if (!subscribers.contains(id)){
            throw std::invalid_argument("The ID doesn't exist");
        }
        subscribers.erase(id);
    }

    private:
        std::map<uint64_t, std::function<void(const Quote&)>> subscribers;
        uint64_t counter = 0;
};

TEST(PublisherTest, SubscriberTest){
    MarketData market_data;
    int number_of_calls = 0;
    int total_bids = 0;

    std::function<void(const Quote&)> my_callback = [&](const Quote& quote){
        number_of_calls++;
        total_bids += quote.bid;
    };
    
    auto id = market_data.subscribe([&](Quote){
        number_of_calls++;
    });

    // how the quote is passed there ? 
    id = market_data.subscribe(my_callback);



    Quote quote{"AAPL", 100, 120, 50};
    market_data.publish(quote); 

    // when call publish -> call all subscribers by the incoming Quote

    EXPECT_EQ(number_of_calls, 2);
    EXPECT_EQ(total_bids, 100);
}

TEST(PublisherTest, SubscriberTest2){
    MarketData market_data;
    int number_of_calls = 0;
    int total_bids = 0;

    std::function<void(const Quote&)> my_callback = [&](const Quote& quote){
        number_of_calls++;
        total_bids += quote.bid;
    };


    auto id = market_data.subscribe(my_callback);

    Quote quote("LVMH", 100, 150, 40);
    market_data.publish(quote);

    EXPECT_EQ(number_of_calls, 1);
    EXPECT_EQ(total_bids, 100);

    quote.bid = 125;
    market_data.publish(quote);

    EXPECT_EQ(quote.bid, 125); 
}

TEST(PublisherTest, Unsubscribe){
    MarketData market_data;
    int number_of_calls = 0;

    std::function<void(const Quote&)> my_callback = [&](const Quote& quote){
        number_of_calls++;

    };

    auto id = market_data.subscribe(my_callback);
    id = market_data.subscribe(my_callback);
    id = market_data.subscribe(my_callback);

    Quote quote("TOTAL", 100, 150, 40);
    quote.ask = 200;

    market_data.publish(quote);
    EXPECT_EQ(number_of_calls, 3);

    market_data.unsubscribe(1);
    market_data.publish(quote);
    EXPECT_EQ(number_of_calls, 5);



}

TEST(PublisherTest, RelialibilityTest){
    MarketData market_data;
    int number_of_calls = 0;

    auto my_callback = [&](const Quote& quote){
        number_of_calls++;
    };

    auto id = market_data.subscribe(my_callback);
    Quote quote{"AAPL", 100, 150};

    market_data.publish(quote);
    EXPECT_EQ(number_of_calls, 1);
    EXPECT_THROW(market_data.unsubscribe(id + 1), std::invalid_argument);

    market_data.publish(quote);
    EXPECT_EQ(number_of_calls, 2);

}


//TODO: one more test case subscribe the market_data DONE
//TODO: one more test validate the change value 
//TODO: unsubscribe the market data and call market data and validate the value
