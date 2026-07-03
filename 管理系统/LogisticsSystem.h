#pragma once
#include "Map.h"
#include "Order.h"
#include "Vehicle.h"
#include "User.h"
#include "Admin.h"
#include "Customer.h"
#include "Exceptions.h"        // 自定义异常
#include <vector>
#include <memory>
#include <string>

class LogisticsSystem {
private:
    Map cityMap;
    std::vector<Order> orders;
    std::vector<std::unique_ptr<Vehicle>> vehicles;   // 多态车辆
    std::vector<std::unique_ptr<User>> users;
    User* currentUser = nullptr;
    bool running = true;
    double totalRevenue = 0.0;

    bool loadMap(const std::string& f);
    bool loadUsers(const std::string& f);
    void initMockData();
    void login();
    void runUserSession();

    // 管理员回调
    void viewAllOrders();
    void assignVehicleToOrder(int orderId);
    void displayMapAndVehicles();
    void stepAllVehicles();
    void cancelOrder(int orderId);
    void showStatistics();

    // 顾客回调
    int placeOrder(Point pickup, Point delivery, int customerId, OrderPriority priority);
    void trackCustomerOrders(int customerId);
    bool cancelCustomerOrder(int orderId);

    Order* findOrderById(int id);
    bool isReachable(Point from, Point to) const;
    void autoChargeVehicles();
    double calculatePrice(Point from, Point to, OrderPriority pri) const;

public:
    LogisticsSystem();
    ~LogisticsSystem();
    void run();
    void saveData();   // 持久化保存
    void loadData();   // 持久化加载
    static int readInt();
    static std::string readLine();
};
