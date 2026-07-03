#include "LogisticsSystem.h"
#include "RoutePlanner.h"
#include "StorageManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>
#include <cmath>

// 安全读取整数
int LogisticsSystem::readInt() {
    int val;
    while (true) {
        std::cin >> val;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "非法输入，请重新输入整数: ";
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
    }
}

// 安全读取行
std::string LogisticsSystem::readLine() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}

// 构造函数
LogisticsSystem::LogisticsSystem() {
    // 尝试加载地图
    if (!loadMap("map.txt")) {
        std::vector<std::string> defMap = {
            "..C.......",   // 2点+C+7点 = 10
            ".#.#.###..",   // 10
            "...#...#..",
            ".#.#.###..",
            "...#......",
            ".###.#.#.C",
            "...#...#..",
            ".#.#.#.#..",
            "...#...#..",
            "....C....."    // 最后一行也确保10字符
        };
        cityMap.loadFromData(defMap);
        std::cout << "地图文件加载失败，使用内置地图。\n";
    }

    // 尝试加载用户和订单数据，失败则初始化演示数据
    loadData();
    if (users.empty() || orders.empty()) {
        std::cout << "从文件加载数据失败，使用默认演示数据。\n";
        initMockData();
    }

    // 1. 清空当前车辆列表
vehicles.clear();

// 2. 扫描地图，寻找可通行的道路格点
std::vector<Point> roads;
for (int y = 0; y < cityMap.getHeight(); ++y) {
    for (int x = 0; x < cityMap.getWidth(); ++x) {
        if (cityMap.isRoad(x, y)) {
            roads.push_back({x, y});
        }
    }
}

// 3. 按照“卡车在前，无人机在后”的顺序创建车辆
// 确保至少有两个道路点用于放置车辆，否则使用安全默认位置
if (roads.size() < 2) {
    std::cerr << "警告：地图中道路点不足，使用默认起点(0,0)创建车辆。\n";
}
Point truckPos = roads.empty() ? Point(0,0) : roads.front();
Point dronePos = roads.size() < 2 ? truckPos : roads.back();
vehicles.push_back(std::make_unique<Truck>(1, truckPos.x, truckPos.y));
vehicles.push_back(std::make_unique<Drone>(2, dronePos.x, dronePos.y));

}

LogisticsSystem::~LogisticsSystem() {
    saveData();  // 退出自动保存
}

// 加载地图文件
bool LogisticsSystem::loadMap(const std::string& f) {
    return cityMap.loadFromFile(f);
}

// 加载用户文件（这里先不实现具体格式，留给 StorageManager）
bool LogisticsSystem::loadUsers(const std::string& f) {
    // 实际上 loadData() 已经使用 StorageManager 加载，这里默认返回 true
    return true;
}

// 初始化模拟数据
void LogisticsSystem::initMockData() {
    users.clear();
    users.push_back(std::make_unique<Admin>("admin", "123456"));
    users.push_back(std::make_unique<Customer>("user1", "pass", 1001, 200.0));
    users.push_back(std::make_unique<Customer>("user2", "pass", 1002, 150.0));
    orders.clear();
    orders.emplace_back(1, 1001, Point(0,0), Point(5,5), OrderPriority::NORMAL, calculatePrice({0,0},{5,5},OrderPriority::NORMAL), 10);
    orders.emplace_back(2, 1002, Point(2,3), Point(8,7), OrderPriority::URGENT, calculatePrice({2,3},{8,7},OrderPriority::URGENT), 10);
    totalRevenue = orders[0].getPrice() + orders[1].getPrice();
    std::cout << "已创建演示数据：2位顾客，2条订单。\n";
}

// 持久化保存
void LogisticsSystem::saveData() {
    StorageManager::saveOrders("orders.csv", orders);
    StorageManager::saveUsers("users.txt", users);
}

// 持久化加载
void LogisticsSystem::loadData() {
    //std::cout << "正在尝试加载文件..." << std::endl;
    orders = StorageManager::loadOrders("orders.csv");
    users = StorageManager::loadUsers("users.txt");
    totalRevenue = 0.0;
    for (const auto& o : orders) if (o.getStatus() == OrderStatus::COMPLETED) totalRevenue += o.getPrice();
}

// 查找订单
Order* LogisticsSystem::findOrderById(int id) {
    for (auto& o : orders) if (o.getId() == id) return &o;
    return nullptr;
}

// 检查可达性
bool LogisticsSystem::isReachable(Point from, Point to) const {
    return !RoutePlanner::findPath(cityMap, from.x, from.y, to.x, to.y).empty();
}

// 价格计算：每格1.5元，加急1.5倍
double LogisticsSystem::calculatePrice(Point from, Point to, OrderPriority pri) const {
    int dist = std::abs(from.x - to.x) + std::abs(from.y - to.y);
    double base = dist * 1.5;
    return pri == OrderPriority::URGENT ? base * 1.5 : base;
}

// ---------- 管理员功能 ----------
void LogisticsSystem::viewAllOrders() {
    if (orders.empty()) { std::cout << "暂无订单。\n"; return; }
    for (const auto& o : orders) std::cout << o.toString() << '\n';
}

void LogisticsSystem::assignVehicleToOrder(int orderId) {
    Order* order = findOrderById(orderId);
    if (!order || order->getStatus() != OrderStatus::PENDING) {
        std::cout << "订单无效或非待处理状态。\n";
        return;
    }

    // 让管理员选择车辆类型
    std::cout << "\n选择车辆类型:\n";
    std::cout << "1. 卡车 (道路行驶，避开障碍)\n";
    std::cout << "2. 无人机 (直线穿障，受航程限制)\n";
    std::cout << "请选择: ";
    int type = readInt();
    std::string targetType = (type == 2) ? "无人机" : "卡车";

    // 寻找指定类型的空闲车辆
    auto it = std::find_if(vehicles.begin(), vehicles.end(),
        [&](const auto& v) {
            return v->isIdle() && v->vehicleType() == targetType;
        });

    if (it == vehicles.end()) {
        std::cout << "没有空闲的" << targetType << "。\n";
        return;
    }

    Point pickup = order->getPickup();
    Point delivery = order->getDelivery();

    // 检查路径可达性（但不计算总步数）
    if (type == 1) {
        auto pathToPickup = RoutePlanner::findPath(cityMap, (*it)->getX(), (*it)->getY(), pickup.x, pickup.y);
        auto pathToDelivery = RoutePlanner::findPath(cityMap, pickup.x, pickup.y, delivery.x, delivery.y);
        if (pathToPickup.empty() || pathToDelivery.empty()) {
            std::cout << targetType << " " << (*it)->getId() << " 路径不可达，无法配送。\n";
            return;
        }
    } else {
    // 无人机：检查当前电量能否覆盖总直线距离（保留低电量安全余量20）
    int directDist = std::abs((*it)->getX() - pickup.x) + std::abs((*it)->getY() - pickup.y)
                     + std::abs(pickup.x - delivery.x) + std::abs(pickup.y - delivery.y);
    int availableSteps = ((*it)->getBattery() - 20) / 2;  // 20 为低电量阈值，2 为每步消耗

    if (availableSteps <= 0 || directDist > availableSteps) {
        std::cout << "无人机 " << (*it)->getId() << " 电量不足以完成全程（需要 " 
                  << directDist << " 步，剩余可用 " << availableSteps << " 步）。\n";
        return;
    }
}


    // 最小启动电量检查（10）
    if ((*it)->getBattery() < 10) {
        std::cout << targetType << " " << (*it)->getId()
                  << " 电量过低，无法启动（当前 " << (*it)->getBattery() << "）。\n";
        return;
    }

    // 执行派单
    if ((*it)->assignOrder(order->getId(), order, cityMap)) {
        std::cout << targetType << " " << (*it)->getId() << " 已接单。\n";
    } else {
        std::cout << "派车失败（未知错误）。\n";
    }
}





void LogisticsSystem::displayMapAndVehicles() {
    std::vector<std::string> grid(cityMap.getHeight(),
                                   std::string(cityMap.getWidth(), '.'));
    for (int y = 0; y < cityMap.getHeight(); ++y)
        for (int x = 0; x < cityMap.getWidth(); ++x) {
            if (cityMap.isObstacle(x, y)) grid[y][x] = '#';
            else if (cityMap.isChargingStation(x, y)) grid[y][x] = 'C';
        }

    for (const auto& o : orders) {
        if (o.getStatus() == OrderStatus::PENDING) {
            grid[o.getPickup().y][o.getPickup().x] = '?';
            grid[o.getDelivery().y][o.getDelivery().x] = '?';
        } else if (o.getStatus() == OrderStatus::GOING_TO_PICKUP ||
                   o.getStatus() == OrderStatus::GOING_TO_DELIVERY) {
            grid[o.getDelivery().y][o.getDelivery().x] = 'X';
        }
    }

    for (const auto& v : vehicles) {
        char sym = 'V';
        switch(v->getState()) {
            case Vehicle::State::IDLE:       sym = 'I'; break;
            case Vehicle::State::TO_PICKUP:  sym = 'P'; break;
            case Vehicle::State::TO_DELIVERY:sym = 'D'; break;
            case Vehicle::State::CHARGING:   sym = '@'; break;
        }
        grid[v->getY()][v->getX()] = sym;
    }

    std::cout << "地图 (I=空闲,P=取货,D=送货,C=充电站,@=充电,?=待处理订单,X=目的地):\n";
    for (const auto& row : grid) {
        for (char c : row) std::cout << c << ' ';
        std::cout << '\n';
    }
    std::cout << "车辆详情:\n";
    for (const auto& v : vehicles) {
        std::cout << v->vehicleType() << v->getId()
                  << " 位置(" << v->getX() << "," << v->getY()
                  << ") 电量:" << v->getBattery();
        if (auto oid = v->getOrderId(); oid.has_value())
            std::cout << " 订单#" << oid.value();
        else if (v->getState() == Vehicle::State::CHARGING)
            std::cout << " 充电中";
        else std::cout << " 空闲";
        std::cout << '\n';
    }
}

void LogisticsSystem::stepAllVehicles() {
    for (auto& v : vehicles) {
        if (auto oid = v->getOrderId(); oid.has_value()) {
            Order* ord = findOrderById(oid.value());
            v->step(ord, cityMap);
        } else {
            v->step(nullptr, cityMap);
        }
    }
    autoChargeVehicles();
    std::cout << "仿真已推进一步。\n";
    displayMapAndVehicles();
}

void LogisticsSystem::autoChargeVehicles() {
    for (auto& v : vehicles) {
        if (v->isIdle() && v->needsCharging() && cityMap.isChargingStation(v->getX(), v->getY()))
            v->startCharging();
    }
}

void LogisticsSystem::cancelOrder(int orderId) {
    Order* ord = findOrderById(orderId);
    if (!ord) { std::cout << "订单不存在。\n"; return; }
    if (ord->getStatus() == OrderStatus::CANCELLED ||
        ord->getStatus() == OrderStatus::COMPLETED) {
        std::cout << "订单已结束，无法取消。\n";
        return;
    }
    for (auto& v : vehicles) {
        if (v->getOrderId().has_value() && v->getOrderId().value() == orderId) {
            v->clearTask();
            std::cout << "已通知" << v->vehicleType() << v->getId() << "取消任务。\n";
            break;
        }
    }
    if (ord->getStatus() == OrderStatus::PENDING) {
        for (auto& u : users) {
            auto cust = dynamic_cast<Customer*>(u.get());
            if (cust && cust->getId() == ord->getCustomerId()) {
                cust->refund(ord->getPrice());
                std::cout << "已将￥" << ord->getPrice() << "退还给顾客 " << cust->getUsername() << "。\n";
                break;
            }
        }
        totalRevenue -= ord->getPrice();
    }
    ord->setStatus(OrderStatus::CANCELLED);
    std::cout << "订单#" << orderId << " 已取消。\n";
}

void LogisticsSystem::showStatistics() {
    int totalOrders = orders.size();
    int completed = 0, cancelled = 0, inProgress = 0, pending = 0;
    for (const auto& o : orders) {
        switch(o.getStatus()) {
            case OrderStatus::COMPLETED: ++completed; break;
            case OrderStatus::CANCELLED: ++cancelled; break;
            case OrderStatus::PENDING:   ++pending; break;
            default: ++inProgress;
        }
    }
    int idleVehicles = 0, chargingVehicles = 0;
    for (const auto& v : vehicles) {
        if (v->isIdle()) ++idleVehicles;
        if (v->getState() == Vehicle::State::CHARGING) ++chargingVehicles;
    }

    std::cout << "\n====== 统计信息 ======\n"
              << "订单总数: " << totalOrders << " | 已完成: " << completed
              << " | 进行中: " << inProgress << " | 待处理: " << pending
              << " | 已取消: " << cancelled << '\n'
              << "总营收: ￥" << totalRevenue << '\n'
              << "车辆总数: " << vehicles.size() << " | 空闲: " << idleVehicles
              << " | 充电中: " << chargingVehicles << '\n'
              << "车辆类型: ";
    for (const auto& v : vehicles)
        std::cout << v->vehicleType() << v->getId() << "(电量:" << v->getBattery() << ") ";
    std::cout << '\n';
    if (totalOrders - cancelled > 0)
        std::cout << "有效订单送达率: " << (completed * 100.0 / (totalOrders - cancelled)) << "%\n";
}

// ---------- 顾客功能 ----------
int LogisticsSystem::placeOrder(Point pickup, Point delivery, int customerId, OrderPriority priority) {
     // ===== 调试信息：打印收到的坐标和地图字符 =====
    //std::cout << "DEBUG: pickup=(" << pickup.x << "," << pickup.y 
            //<< ") char='" << cityMap.getGrid()[pickup.y][pickup.x] << "'\n";
    //std::cout << "DEBUG: delivery=(" << delivery.x << "," << delivery.y 
            //<< ") char='" << cityMap.getGrid()[delivery.y][delivery.x] << "'\n";
    // ===============

    if (!cityMap.isRoad(pickup.x, pickup.y) || !cityMap.isRoad(delivery.x, delivery.y)) {
        std::cout << "取/送货点不在道路上！\n";
        return -1;
    }
    if (!isReachable(pickup, delivery)) {
        std::cout << "两点之间无有效路径（卡车不可达），请重新选择。\n";
        return -1;
    }
    double price = calculatePrice(pickup, delivery, priority);
    Customer* cust = nullptr;
    for (auto& u : users) {
        auto c = dynamic_cast<Customer*>(u.get());
        if (c && c->getId() == customerId) { cust = c; break; }
    }
    if (!cust) { std::cout << "顾客不存在。\n"; return -1; }
    if (cust->getBalance() < price) {
        throw InsufficientBalanceException("余额不足（当前: ￥" +
            std::to_string(cust->getBalance()) + "，需要: ￥" + std::to_string(price) + "）");
    }
    cust->deduct(price);
    totalRevenue += price;
    int newId = orders.empty() ? 1 : orders.back().getId() + 1;
    int dist = std::abs(pickup.x - delivery.x) + std::abs(pickup.y - delivery.y);
    orders.push_back(Order(newId, customerId, pickup, delivery, priority, price, dist)); // 使用 push_back
    std::cout << "订单已创建，ID=" << newId
              << " (" << (priority==OrderPriority::URGENT?"加急":"普通")
              << ") ￥" << price << "。\n";
    return newId;
}

void LogisticsSystem::trackCustomerOrders(int customerId) {
    bool found = false;
    for (const auto& o : orders)
        if (o.getCustomerId() == customerId) { std::cout << o.toString() << '\n'; found = true; }
    if (!found) std::cout << "您还没有订单。\n";
}

bool LogisticsSystem::cancelCustomerOrder(int orderId) {
    Order* ord = findOrderById(orderId);
    if (!ord) { std::cout << "订单不存在。\n"; return false; }
    auto cust = dynamic_cast<Customer*>(currentUser);
    if (!cust || ord->getCustomerId() != cust->getId()) {
        std::cout << "您无权取消此订单。\n";
        return false;
    }
    if (ord->getStatus() != OrderStatus::PENDING) {
        std::cout << "只能取消待处理状态的订单。\n";
        return false;
    }
    cancelOrder(orderId);
    return true;
}

// ---------- 核心登录与会话 ----------
void LogisticsSystem::login() {
    std::cout << "用户名: ";
    std::string name = readLine();
    std::cout << "密码: ";
    std::string pwd = readLine();
    auto it = std::find_if(users.begin(), users.end(),
                           [&](const auto& u){ return u->getUsername() == name && u->checkPassword(pwd); });
    if (it != users.end()) {
        currentUser = it->get();
        if (auto ad = dynamic_cast<Admin*>(currentUser)) {
            ad->setCallbacks(
                [this](){ viewAllOrders(); },
                [this](int id){ assignVehicleToOrder(id); },
                [this](){ displayMapAndVehicles(); },
                [this](){ stepAllVehicles(); },
                [this](){ showStatistics(); },
                [this](int id){ cancelOrder(id); }
            );
        } else if (auto cu = dynamic_cast<Customer*>(currentUser)) {
            cu->setCallbacks(
                [this](Point p, Point d, int cid, OrderPriority pri){ return placeOrder(p, d, cid, pri); },
                [this](int cid){ trackCustomerOrders(cid); },
                [this](int oid){ return cancelCustomerOrder(oid); }
            );
        }
        std::cout << "登录成功，欢迎 " << name << "!\n";
    } else {
        std::cout << "用户名或密码错误。\n";
        currentUser = nullptr;
    }
}

void LogisticsSystem::runUserSession() {
    if (currentUser) {
        try {
            currentUser->showMenu();
        } catch (const InsufficientBalanceException& e) {
            std::cout << "错误: " << e.what() << '\n';
        }
    }
    currentUser = nullptr;
}

// 主循环
void LogisticsSystem::run() {
    std::cout << "===== 智能物流配送系统 (增强多态版) =====\n";
    while (running) {
        if (!currentUser) {
            std::cout << "\n主菜单: 1.登录  2.退出\n选择: ";
            int opt = readInt();
            if (opt == 2) running = false;
            else if (opt == 1) login();
            else std::cout << "无效选项。\n";
        } else {
            runUserSession();
        }
    }
    std::cout << "系统已关闭。\n";
}
