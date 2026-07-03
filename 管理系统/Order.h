#pragma once
#include "Map.h"
#include <string>

enum class OrderStatus {
    PENDING,
    GOING_TO_PICKUP,
    GOING_TO_DELIVERY,
    COMPLETED,
    CANCELLED
};

enum class OrderPriority { NORMAL, URGENT };

class Order {
private:
    int id;
    int customerId;
    Point pickup, delivery;
    OrderStatus status;
    OrderPriority priority;
    double price;   // 订单价格
    int distance;   // 起终点曼哈顿距离（用于计费）
public:
    Order(int id, int custId, Point pick, Point deliv,
          OrderPriority pri = OrderPriority::NORMAL, double price_ = 0, int dist = 0);
    int getId() const { return id; }
    int getCustomerId() const { return customerId; }
    Point getPickup() const { return pickup; }
    Point getDelivery() const { return delivery; }
    OrderStatus getStatus() const { return status; }
    void setStatus(OrderStatus s) { status = s; }
    OrderPriority getPriority() const { return priority; }
    double getPrice() const { return price; }
    int getDistance() const { return distance; }
    std::string statusToString() const;
    std::string priorityToString() const;
    std::string toString() const;
};
