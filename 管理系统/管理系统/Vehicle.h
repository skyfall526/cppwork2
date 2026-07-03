#pragma once
#include "Map.h"
#include "Order.h"
#include <queue>
#include <optional>

class Vehicle {
public:
    enum class State { IDLE, TO_PICKUP, TO_DELIVERY, CHARGING };
    bool isGoingToCharge() const { return goingToCharge; }
    State getSavedState() const { return savedState; }

    Point findNearestChargingStation(const Map& map) const;
    void goToCharge(const Map& map);                          // 开始前往充电站
protected:
    int id;
    int x, y;
    State state;
    std::optional<int> currentOrderId;
    std::queue<Point> path;
    int battery;
    static const int MAX_BATTERY = 100;
    static const int MOVE_COST = 2;
    static const int LOW_BATTERY = 20;
    bool goingToCharge = false;          // 是否正在前往充电站
    State savedState = State::IDLE;      // 前往充电站前的任务状态（TO_PICKUP/TO_DELIVERY）

public:
    Vehicle(int id, int startX, int startY);
    virtual ~Vehicle() = default;

    int getId() const { return id; }
    int getX() const { return x; }
    int getY() const { return y; }
    State getState() const { return state; }
    bool isIdle() const { return state == State::IDLE; }
    std::optional<int> getOrderId() const { return currentOrderId; }
    int getBattery() const { return battery; }

    // 纯虚函数：寻路策略由子类实现
    virtual std::queue<Point> calculatePath(const Map& map, Point from, Point to) const = 0;
    virtual std::string vehicleType() const = 0;

    bool assignOrder(int orderId, Order* order, const Map& map);
    void step(Order* order, const Map& map);
    void clearTask();
    void startCharging();
    void charge();
    bool needsCharging() const { return battery <= LOW_BATTERY; }
    int maxRange() const { return (MAX_BATTERY - LOW_BATTERY) / MOVE_COST; } // 可用航程
};

// 卡车：只能走道路
class Truck : public Vehicle {
public:
    Truck(int id, int startX, int startY);
    std::queue<Point> calculatePath(const Map& map, Point from, Point to) const override;
    std::string vehicleType() const override { return "卡车"; }
};

// 无人机：无视障碍，直线飞行，但受最大航程限制
class Drone : public Vehicle {
public:
    Drone(int id, int startX, int startY);
    std::queue<Point> calculatePath(const Map& map, Point from, Point to) const override;
    std::string vehicleType() const override { return "无人机"; }
};
