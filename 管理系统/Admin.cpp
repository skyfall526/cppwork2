#include "Admin.h"
#include "LogisticsSystem.h"   // 在这里包含，没有循环
#include <iostream>

Admin::Admin(const std::string& name, const std::string& pwd) : User(name, pwd) {}

void Admin::setCallbacks(ViewFunc v, AssignFunc a, DisplayFunc d, StepFunc s,
                         StatsFunc st, CancelFunc c) {
    viewOrders = std::move(v);
    assignVehicle = std::move(a);
    displayMap = std::move(d);
    stepSim = std::move(s);
    showStats = std::move(st);
    cancelOrder = std::move(c);
}

void Admin::showMenu() {
    int ch;
    do {
        std::cout << "\n===== 管理员菜单 =====\n"
                  << "1. 查看所有订单\n"
                  << "2. 派车处理订单\n"
                  << "3. 显示地图与车辆\n"
                  << "4. 推动仿真一步\n"
                  << "5. 取消订单\n"
                  << "6. 查看统计信息\n"
                  << "7. 退出登录\n"
                  << "选择: ";
        ch = LogisticsSystem::readInt();
        switch(ch) {
            case 1: if (viewOrders) viewOrders(); break;
            case 2: {
                std::cout << "输入订单ID: ";
                int oid = LogisticsSystem::readInt();
                if (assignVehicle) assignVehicle(oid);
                break;
            }
            case 3: if (displayMap) displayMap(); break;
            case 4: if (stepSim) stepSim(); break;
            case 5: {
                std::cout << "输入要取消的订单ID: ";
                int oid = LogisticsSystem::readInt();
                if (cancelOrder) cancelOrder(oid);
                break;
            }
            case 6: if (showStats) showStats(); break;
            case 7: std::cout << "退出管理员账号。\n"; break;
            default: std::cout << "无效选项。\n";
        }
    } while (ch != 7);
}
