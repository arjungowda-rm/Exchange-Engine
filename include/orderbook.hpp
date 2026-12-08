
//designing the orderbook

#pragma once
#include "order.hpp"
#include <map>  
#include<unordered_map>
#include<cstdint>
#include<list>
#include<functional>

class OrderBook {
    private:
        struct OrderLocation{
            OrderSide side;
            int64_t price;
            std::list<Order>::iterator orderIterator;
        };
        std::map<int64_t,std::list<Order>,std::greater<int64_t>> buyOrders;
        std::map<int64_t,std::list<Order>,std::less<int64_t>> sellOrders;
        std::unordered_map<uint64_t, OrderLocation> orderIndex;
    public:
        OrderBook();
        void addOrder(const Order& order);
        bool cancelOrder(uint64_t orderID);
        void printOrderBook() const;
};
