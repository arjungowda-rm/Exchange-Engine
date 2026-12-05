
//defining the Order class

#include "../include/Order.hpp"
#include <stdexcept>

Order::Order(uint64_t orderID, int64_t price, uint64_t quantity, OrderSide side, OrderType type, uint64_t sequenceNumber)
    : orderID(orderID), price(price), originalQuantity(quantity), remainingQuantity(quantity), side(side), type(type), sequenceNumber(sequenceNumber), status(OrderStatus::OPEN) {}

uint64_t Order::getOrderID() const {
    return orderID;
}

int64_t Order::getPrice() const {
    return price;
}

uint64_t Order::getOriginalQuantity() const {
    return originalQuantity;
}

uint64_t Order::getRemainingQuantity() const {
    return remainingQuantity;
}

OrderSide Order::getSide() const {
    return side;
}

OrderType Order::getType() const {
    return type;
}

OrderStatus Order::getStatus() const {
    return status;
}

uint64_t Order::getSequenceNumber() const {
    return sequenceNumber;
}

void Order::execute(uint64_t quantity) {
    if (status == OrderStatus::CANCELLED ||status == OrderStatus::FILLED) {
        throw std::invalid_argument("Order cannot be executed");
    }
    if (quantity==0 || quantity>remainingQuantity) {
        throw std::invalid_argument("Execution quantity must be greater than 0 and less than or equal to the remaining quantity.");
    }
    remainingQuantity-=quantity;
    if (remainingQuantity==0) {
        status = OrderStatus::FILLED;
    } else {
        status = OrderStatus::PARTIALLY_FILLED;
    }
}