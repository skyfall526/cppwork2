#pragma once
#include "User.h"
#include <functional>

class LogisticsSystem; // 前置声明，避免循环

class Admin : public User {
public:
    using ViewFunc   = std::function<void()>;
    using AssignFunc = std::function<void(int)>;
    using DisplayFunc= std::function<void()>;
    using StepFunc   = std::function<void()>;
    using StatsFunc  = std::function<void()>;
    using CancelFunc = std::function<void(int)>;

private:
    ViewFunc viewOrders;
    AssignFunc assignVehicle;
    DisplayFunc displayMap;
    StepFunc stepSim;
    StatsFunc showStats;
    CancelFunc cancelOrder;

public:
    Admin(const std::string& name, const std::string& pwd);
    void showMenu() override;  // 只声明，实现在 .cpp
    bool canViewOrder(const Order& o) const override { return true; }
    void setCallbacks(ViewFunc v, AssignFunc a, DisplayFunc d, StepFunc s,
                      StatsFunc st, CancelFunc c);
};
