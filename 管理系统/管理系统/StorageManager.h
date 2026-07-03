#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Order.h"
#include "User.h"

class StorageManager {
public:
    // 保存订单到 CSV 文件
    static bool saveOrders(const std::string& filename, const std::vector<Order>& orders);
    // 从 CSV 加载订单
    static std::vector<Order> loadOrders(const std::string& filename);
    // 保存用户（含余额）到文本文件
    static bool saveUsers(const std::string& filename,
                          const std::vector<std::unique_ptr<User>>& users);
    // 加载用户，返回类型为 unique_ptr 容器
    static std::vector<std::unique_ptr<User>> loadUsers(const std::string& filename);
};
