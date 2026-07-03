#pragma once
#include "User.h"
#include <functional>
#include "Map.h"  // Point 定义

enum class OrderPriority;  // 前置声明

class LogisticsSystem;  // 前置声明

class Customer : public User {
public:
    using PlaceFunc  = std::function<int(Point, Point, int, OrderPriority)>;
    using TrackFunc  = std::function<void(int)>;
    using CancelFunc = std::function<bool(int)>;

private:
    int customerId;
    double balance;
    PlaceFunc placeOrder;
    TrackFunc trackOrder;
    CancelFunc cancelOrder;

public:
    Customer(const std::string& name, const std::string& pwd, int id, double initBalance = 100.0);
    void showMenu() override;
    bool canViewOrder(const Order& o) const override;
    int getId() const { return customerId; }
    double getBalance() const { return balance; }
    void deduct(double amount) { balance -= amount; }
    void refund(double amount) { balance += amount; }
    void setCallbacks(PlaceFunc pl, TrackFunc tr, CancelFunc ca);
};
