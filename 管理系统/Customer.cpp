#include "Customer.h"
#include "LogisticsSystem.h"
#include <iostream>
#include "Order.h"  // for OrderPriority, OrderStatus

Customer::Customer(const std::string& name, const std::string& pwd, int id, double initBalance)
    : User(name, pwd), customerId(id), balance(initBalance) {}

bool Customer::canViewOrder(const Order& o) const {
    return o.getCustomerId() == customerId;
}

void Customer::setCallbacks(PlaceFunc pl, TrackFunc tr, CancelFunc ca) {
    placeOrder = std::move(pl);
    trackOrder = std::move(tr);
    cancelOrder = std::move(ca);
}

void Customer::showMenu() {
    int ch;
    do {
        std::cout << "\n===== 顾客菜单 (" << username << ") 余额: ￥" << balance << " =====\n"
                  << "1. 下新订单\n"
                  << "2. 追踪我的订单\n"
                  << "3. 取消我的订单\n"
                  << "4. 退出登录\n"
                  << "选择: ";
        ch = LogisticsSystem::readInt();
        switch(ch) {
            case 1: {
                        int px, py, dx, dy, pr;
                        std::cout << "取货 x: ";
                        px = LogisticsSystem::readInt();
                        std::cout << "取货 y: ";
                        py = LogisticsSystem::readInt();
                        std::cout << "送货 x: ";
                        dx = LogisticsSystem::readInt();
                        std::cout << "送货 y: ";
                        dy = LogisticsSystem::readInt();
                        std::cout << "优先级 (0普通 1加急): ";
                        pr = LogisticsSystem::readInt();
                        if (placeOrder)
                            placeOrder(Point(px, py), Point(dx, dy), customerId,
                            pr == 1 ? OrderPriority::URGENT : OrderPriority::NORMAL);
                        break;
                    }

            case 2: if (trackOrder) trackOrder(customerId); break;
            case 3: {
                std::cout << "输入要取消的订单ID: ";
                int oid = LogisticsSystem::readInt();
                if (cancelOrder) cancelOrder(oid);
                break;
            }
            case 4: std::cout << "退出顾客账号。\n"; break;
            default: std::cout << "无效选项。\n";
        }
    } while (ch != 4);
}
