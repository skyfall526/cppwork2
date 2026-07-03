#pragma once
#include "Vehicle.h"
#include <memory>
#include <string>
#include <stdexcept>

class VehicleFactory {
public:
    static std::unique_ptr<Vehicle> createVehicle(const std::string& type, int id, int x, int y) {
        if (type == "truck" || type == "卡车")
            return std::make_unique<Truck>(id, x, y);
        else if (type == "drone" || type == "无人机")
            return std::make_unique<Drone>(id, x, y);
        else
            throw std::invalid_argument("未知车辆类型: " + type);
    }
};
