#include "Vehicle.h"
#include "RoutePlanner.h"
#include <iostream>
#include <cmath>

// ========== Vehicle 基类实现 ==========
Vehicle::Vehicle(int id, int startX, int startY)
    : id(id), x(startX), y(startY), state(State::IDLE), battery(MAX_BATTERY) {}

bool Vehicle::assignOrder(int orderId, Order* order, const Map& map) {
    if (!order || order->getStatus() != OrderStatus::PENDING) return false;
    if (needsCharging()) {
        std::cerr << vehicleType() << " " << id << " 电量低，无法接单。\n";
        return false;
    }
    // 先计算去向取货点的路径
    auto toPickup = calculatePath(map, {x, y}, order->getPickup());
    auto toDelivery = calculatePath(map, order->getPickup(), order->getDelivery());
    if (toPickup.empty() || toDelivery.empty()) {
        std::cerr << vehicleType() << " " << id << " 路径不可达。\n";
        return false;
    }
    // 清空原有路径并合并
    while (!path.empty()) path.pop();
    while (!toPickup.empty()) {
        path.push(toPickup.front()); toPickup.pop();
    }
    while (!toDelivery.empty()) {
        path.push(toDelivery.front()); toDelivery.pop();
    }
    currentOrderId = orderId;
    state = State::TO_PICKUP;
    order->setStatus(OrderStatus::GOING_TO_PICKUP);
    return true;
}

void Vehicle::step(Order* order, const Map& map) {
    if (state == State::CHARGING) {
        // 充电逻辑
        if (battery >= MAX_BATTERY) {
            battery = MAX_BATTERY;
            // 充电完成：恢复之前保存的任务状态
            if (goingToCharge) {
                // 刚从充电中恢复，恢复原任务状态
                state = savedState;
                goingToCharge = false;
                // 重新规划到原目标的路径
                if (order && currentOrderId.has_value()) {
                    Point target = (state == State::TO_PICKUP) ? order->getPickup() : order->getDelivery();
                    auto newPath = calculatePath(map, {x, y}, target);
                    if (!newPath.empty()) {
                        path = std::queue<Point>();
                        while (!newPath.empty()) {
                            path.push(newPath.front());
                            newPath.pop();
                        }
                        std::cout << vehicleType() << id << " 充电完成，恢复任务。\n";
                    } else {
                        std::cerr << vehicleType() << id << " 充电后无法找到路径，任务中止。\n";
                        clearTask();
                    }
                }
            } else {
                state = State::IDLE; // 非任务充电，充满后空闲
            }
        } else {
            battery += 15;   // 每回合充电15
            if (battery > MAX_BATTERY) battery = MAX_BATTERY;
        }
        return;
    }

    // ========== 任务中电量不足的处理 ==========
    if ((state == State::TO_PICKUP || state == State::TO_DELIVERY) && battery < MOVE_COST) {
        if (!map.isChargingStation(x, y)) {
            // 不在充电站，自动前往最近充电站
            goToCharge(map);
            return;  // 本回合不移动，去充电
        } else {
            // 已经在充电站上，开始充电
            startCharging();
            // 保存当前状态以便充满后恢复
            savedState = state;
            goingToCharge = true;  // 标记为任务中的充电
            while (!path.empty()) path.pop();
            return;
        }
    }

    // ========== 正常移动逻辑 ==========
    if (path.empty()) {
        // 如果路径为空但有任务（可能是充电后恢复，重新规划路径）
        if (currentOrderId.has_value() && order && !goingToCharge) {
            Point target = (state == State::TO_PICKUP) ? order->getPickup() : order->getDelivery();
            auto newPath = calculatePath(map, {x, y}, target);
            if (!newPath.empty()) {
                while (!newPath.empty()) {
                    path.push(newPath.front());
                    newPath.pop();
                }
                // 重新规划后继续下面移动
            } else {
                // 无法到达目标，中止任务
                std::cerr << vehicleType() << id << " 无法到达目标，任务中止。\n";
                order->setStatus(OrderStatus::CANCELLED);
                clearTask();
                return;
            }
        } else {
            return; // 真的没事可做
        }
    }

    // 取下一步
    Point next = path.front();
    path.pop();
    x = next.x; y = next.y;
    battery -= MOVE_COST;

    // 到达取货点
    if (order && x == order->getPickup().x && y == order->getPickup().y && state == State::TO_PICKUP) {
        state = State::TO_DELIVERY;
        order->setStatus(OrderStatus::GOING_TO_DELIVERY);
        // 清空当前路径，下一步会重新规划去送货点的路径
        path = std::queue<Point>();
    }
    // 到达送货点
    else if (order && x == order->getDelivery().x && y == order->getDelivery().y && state == State::TO_DELIVERY) {
        order->setStatus(OrderStatus::COMPLETED);
        std::cout << vehicleType() << id << " 已完成订单 #" << order->getId() << "。\n";
        clearTask();
        return;
    }

    // 移动后，如果正好在充电站且电量低，自动开始充电
    if (map.isChargingStation(x, y) && needsCharging() && (state == State::TO_PICKUP || state == State::TO_DELIVERY)) {
        std::cout << vehicleType() << id << " 抵达充电站，自动充电。\n";
        savedState = state;
        goingToCharge = true;
        startCharging();
        while (!path.empty()) path.pop();
    }
}


void Vehicle::clearTask() {
    currentOrderId.reset();
    state = State::IDLE;
    while (!path.empty()) path.pop();
}

void Vehicle::startCharging() {
    state = State::CHARGING;
    std::cout << vehicleType() << id << " 开始充电。\n";
}

void Vehicle::charge() {
    if (state != State::CHARGING) return;
    battery += 15;
    if (battery >= MAX_BATTERY) {
        battery = MAX_BATTERY;
        state = State::IDLE;  // 临时变为空闲
        // 如果之前有中断的任务，重新规划路径并继续
        if (currentOrderId.has_value()) {
            // 需要外部传入 order 和 map，这里调用者 step 会处理。
            // 我们在 step 开头会检查到 state == IDLE 但有 currentOrderId，重新规划。
            // 或者在这里直接设置状态为 savedState，然后让 step 重新规划路径。
            state = savedState;          // 恢复原状态
            goingToCharge = false;
            // path 已在充电前清空，所以下一步 step 会发现 path 为空，我们可以重新计算路径
        }
        std::cout << vehicleType() << id << " 充电完成。\n";
    }
}


// ========== Truck 实现 ==========
Truck::Truck(int id, int startX, int startY) : Vehicle(id, startX, startY) {}

std::queue<Point> Truck::calculatePath(const Map& map, Point from, Point to) const {
    return RoutePlanner::findPath(map, from.x, from.y, to.x, to.y);
}

// ========== Drone 实现 ==========
Drone::Drone(int id, int startX, int startY) : Vehicle(id, startX, startY) {  battery = 50; }

std::queue<Point> Drone::calculatePath(const Map& map, Point from, Point to) const {
    // 无人机直线飞行，无视障碍，仅检查曼哈顿距离是否超过可用航程
    int dist = std::abs(from.x - to.x) + std::abs(from.y - to.y);
    int range = maxRange();
    if (dist > range) {
        std::cerr << "无人机" << id << " 航程不足（需要" << dist << "，最大" << range << "）。\n";
        return {};
    }
    std::queue<Point> q;
    int cx = from.x, cy = from.y;
    while (!(cx == to.x && cy == to.y)) {
        if (cx < to.x) ++cx;
        else if (cx > to.x) --cx;
        else if (cy < to.y) ++cy;
        else if (cy > to.y) --cy;
        q.push({cx, cy});
    }
    return q;
}

Point Vehicle::findNearestChargingStation(const Map& map) const {
    Point best = {x, y};
    int minDist = std::numeric_limits<int>::max();
    for (int iy = 0; iy < map.getHeight(); ++iy) {
        for (int ix = 0; ix < map.getWidth(); ++ix) {
            if (map.isChargingStation(ix, iy)) {
                int dist = std::abs(x - ix) + std::abs(y - iy);
                if (dist < minDist) {
                    minDist = dist;
                    best = {ix, iy};
                }
            }
        }
    }
    return best;
}

void Vehicle::goToCharge(const Map& map) {
    // 找出最近充电站
    Point target = findNearestChargingStation(map);
    auto chargePath = calculatePath(map, {x, y}, target);
    if (chargePath.empty()) {
        std::cout << vehicleType() << id << " 无法到达任何充电站，任务失败。\n";
        clearTask();
        return;
    }

    // 保存当前状态和任务
    savedState = state;
    goingToCharge = true;

    // 清空原路径，替换为去充电站的路径
    path = std::queue<Point>();  // 清空
    while (!chargePath.empty()) {
        path.push(chargePath.front());
        chargePath.pop();
    }
    // 状态保持不变（仍然是 TO_PICKUP 或 TO_DELIVERY），但实际在去充电
    std::cout << vehicleType() << id << " 电量不足，自动前往充电站 (" 
              << target.x << "," << target.y << ")。\n";
}
