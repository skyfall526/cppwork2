#include "StorageManager.h"
#include "Admin.h"      // <--- 必须添加，解决 dynamic_cast 报错
#include "Customer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <memory>       // <--- 必须添加

// 保存订单
bool StorageManager::saveOrders(const std::string& filename,
                                const std::vector<Order>& orders) {
    std::ofstream out(filename);
    if (!out) return false;
    for (const auto& o : orders) {
        out << o.getId() << ","
            << o.getCustomerId() << ","
            << o.getPickup().x << "," << o.getPickup().y << ","
            << o.getDelivery().x << "," << o.getDelivery().y << ","
            << static_cast<int>(o.getStatus()) << ","
            << static_cast<int>(o.getPriority()) << ","
            << o.getPrice() << ","
            << o.getDistance() << "\n";
    }
    return true;
}

// 加载订单
std::vector<Order> StorageManager::loadOrders(const std::string& filename) {
    std::vector<Order> orders;
    std::ifstream in(filename);
    if (!in) return orders;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        int id, custId, px, py, dx, dy, statusInt, priInt, dist;
        double price;
        char comma;
        if (iss >> id >> comma >> custId >> comma >> px >> comma >> py >> comma
                >> dx >> comma >> dy >> comma >> statusInt >> comma >> priInt
                >> comma >> price >> comma >> dist) {
            OrderStatus status = static_cast<OrderStatus>(statusInt);
            OrderPriority pri = static_cast<OrderPriority>(priInt);
            orders.emplace_back(id, custId, Point(px, py), Point(dx, dy), pri, price, dist);
            orders.back().setStatus(status);
        }
    }
    return orders;
}

// 保存用户
bool StorageManager::saveUsers(const std::string& filename,
                               const std::vector<std::unique_ptr<User>>& users) {
    std::ofstream out(filename);
    if (!out) return false;
    for (const auto& u : users) {
        if (auto admin = dynamic_cast<Admin*>(u.get())) {
            out << "admin " << admin->getUsername() << " 123456\n";
        } else if (auto cust = dynamic_cast<Customer*>(u.get())) {
            out << "customer " << cust->getUsername() << " pass "
                << cust->getId() << " " << cust->getBalance() << "\n";
        }
    }
    return true;
}

// 加载用户
std::vector<std::unique_ptr<User>> StorageManager::loadUsers(const std::string& filename) {
    std::vector<std::unique_ptr<User>> users;
    std::ifstream file(filename);
    if (!file) return users;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        std::string role, name, pwd;
        iss >> role >> name >> pwd;
        if (role == "admin") {
            users.push_back(std::make_unique<Admin>(name, pwd));
        } else if (role == "customer") {
            int id; double bal = 100.0;
            if (iss >> id) { iss >> bal; }
            users.push_back(std::make_unique<Customer>(name, pwd, id, bal));
        }
    }
    return users;
}
