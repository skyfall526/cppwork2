#pragma once
#include <memory>
#include <vector>

// 观察者接口
class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onOrderChanged() = 0;
    virtual void onVehicleChanged() = 0;
};

// 主题（此处简化，直接在系统类中通知）
class Subject {
    std::vector<IObserver*> observers;
public:
    void attach(IObserver* obs) { observers.push_back(obs); }
    void notifyOrderChanged() {
        for (auto* obs : observers) obs->onOrderChanged();
    }
    void notifyVehicleChanged() {
        for (auto* obs : observers) obs->onVehicleChanged();
    }
};
