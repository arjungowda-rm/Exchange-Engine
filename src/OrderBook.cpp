
//implementing the OrderBook class

#include "../include/OrderBook.hpp"
#include <stdexcept>
#include<iterator>

OrderBook::OrderBook() {
}

void OrderBook::addOrder(const Order& order) {
    // Validate the order before adding it to the order book
    uint64_t orderID = order.getOrderID();
    if(orderIndex.find(orderID) != orderIndex.end()) {
        throw std::invalid_argument("Duplicate Order ID");
    }
    if (order.getPrice() <= 0 ) {
        throw std::invalid_argument("Price must be greater than 0");
    }
    if (order.getOriginalQuantity() <= 0) {
        throw std::invalid_argument("Quantity must be greater than 0");
    }
    // Add the order to the appropriate side of the order book
    if (order.getSide()==OrderSide::BUY){
        auto& orderPriceLevel=buyOrders[order.getPrice()];
        orderPriceLevel.push_back(order);
        auto it=std::prev(orderPriceLevel.end());
        orderIndex.emplace(orderID,OrderLocation{OrderSide::BUY, order.getPrice(), it});
    }
    else if (order.getSide()==OrderSide::SELL){
        auto& orderPriceLevel=sellOrders[order.getPrice()];
        orderPriceLevel.push_back(order);
        auto it=std::prev(orderPriceLevel.end());
        orderIndex.emplace(orderID,OrderLocation{OrderSide::SELL, order.getPrice(), it});
    }
    else {
        throw std::invalid_argument("Invalid Order Side");
    }
}

bool OrderBook::cancelOrder(uint64_t orderID) {
    auto indexIT=orderIndex.find(orderID);
    if(indexIT==orderIndex.end()){
        return false; 
    }
    OrderSide side=indexIT->second.side;
    int64_t price=indexIT->second.price;
    auto orderIT=indexIT->second.orderIterator;
    if (side==OrderSide::BUY){
        auto priceLevelIT=buyOrders.find(price);
        priceLevelIT->second.erase(orderIT);
        if(priceLevelIT->second.empty()){
            buyOrders.erase(priceLevelIT);
        }
    }
    else if (side==OrderSide::SELL){
        auto priceLevelIT=sellOrders.find(price);
        priceLevelIT->second.erase(orderIT);
        if(priceLevelIT->second.empty()){
            sellOrders.erase(priceLevelIT);
        }
    }
    orderIndex.erase(indexIT);
    return true;
}

void OrderBook::printOrderBook() const {
   
}