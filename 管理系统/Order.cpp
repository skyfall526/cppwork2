#include "Order.h"

Order::Order(int id, int custId, Point pick, Point deliv,
             OrderPriority pri, double price_, int dist)
    : id(id), customerId(custId), pickup(pick), delivery(deliv),
      status(OrderStatus::PENDING), priority(pri), price(price_), distance(dist) {}

std::string Order::statusToString() const {
    switch (status) {
        case OrderStatus::PENDING:          return "待处理";
        case OrderStatus::GOING_TO_PICKUP:  return "取货中";
        case OrderStatus::GOING_TO_DELIVERY: return "送货中";
        case OrderStatus::COMPLETED:        return "已完成";
        case OrderStatus::CANCELLED:        return "已取消";
        default:                            return "未知";
    }
}

std::string Order::priorityToString() const {
    return priority == OrderPriority::URGENT ? "加急" : "普通";
}

std::string Order::toString() const {
    return "订单#" + std::to_string(id) + " [" + priorityToString() + "] "
           + "顾客:" + std::to_string(customerId)
           + " 取(" + std::to_string(pickup.x) + "," + std::to_string(pickup.y) + ")"
           + " 送(" + std::to_string(delivery.x) + "," + std::to_string(delivery.y) + ")"
           + " 距离:" + std::to_string(distance)
           + " 价格:" + std::to_string(price)
           + " 状态:" + statusToString();
}
