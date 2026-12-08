
//designing the orderbook

#pragma once
#include "order.hpp"
#include <map>  
#include<deque>
#include<unordered_map>
#include<cstdint>

class OrderBook {
    private:
        std::map<int64_t,std::deque<Order>,std::greater<int64_t>> buyOrders;
        std::map<int64_t,std::deque<Order>,std::less<int64_t>> sellOrders;
    public:
        OrderBook();
        void addOrder(const Order& order);
        bool cancelOrder(uint64_t orderID);
};
