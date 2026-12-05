
//declaring the basic order class and structures

#pragma once
#include<cstdint>

enum class OrderSide{
    BUY,
    SELL
};

enum class OrderType{
    LIMIT,
    MARKET
};

enum class OrderStatus{
    OPEN,
    PARTIALLY_FILLED,
    FILLED,
    CANCELLED
};

class Order{
    private:
        uint64_t orderID;
        int64_t price;
        uint64_t originalQuantity;
        uint64_t remainingQuantity;
        OrderSide side;
        OrderType type;
        OrderStatus status;
        uint64_t sequenceNumber;
    public:
        Order(uint64_t orderID, int64_t price, uint64_t quantity, OrderSide side, OrderType type, uint64_t sequenceNumber);
        uint64_t getOrderID() const;
        int64_t getPrice() const;
        uint64_t getOriginalQuantity() const;
        uint64_t getRemainingQuantity() const;
        OrderSide getSide() const;
        OrderType getType() const;
        OrderStatus getStatus() const;
        uint64_t getSequenceNumber() const;

        void execute(uint64_t quantity);
};