//implementing the OrderBook class
#include "../include/OrderBook.hpp"

OrderBook::OrderBook() {
}

void OrderBook::addOrder(const Order& order) {
    if (order.getSide()==OrderSide::BUY) {
        buyOrders[order.getPrice()].push_back(order);
    } else {
        sellOrders[order.getPrice()].push_back(order);
    }
}

bool OrderBook::cancelOrder(uint64_t orderID) {
    return false;
}