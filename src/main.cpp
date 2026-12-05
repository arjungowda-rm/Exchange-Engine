#include <iostream>
#include "../include/Order.hpp"
int main() {
    Order order(
        101,
        10500,
        100,
        OrderSide::BUY,
        OrderType::LIMIT,
        1
    );
    std::cout << "Order ID: " << order.getOrderID() << '\n';
    std::cout << "Price: "
              << order.getPrice() / 100.0 << '\n';
    std::cout << "Original Quantity: "
              << order.getOriginalQuantity() << '\n';
    order.execute(40);
    std::cout << "Remaining Quantity: "
              << order.getRemainingQuantity() << '\n';
    std::cout << "Sequence Number: " << order.getSequenceNumber() << '\n';
    return 0;
}