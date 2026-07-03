#pragma once
#include <stdexcept>
#include <string>

// 余额不足异常
class InsufficientBalanceException : public std::runtime_error {
public:
    explicit InsufficientBalanceException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// 路径不可达异常
class PathUnreachableException : public std::runtime_error {
public:
    explicit PathUnreachableException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// 车辆不可用异常
class VehicleUnavailableException : public std::runtime_error {
public:
    explicit VehicleUnavailableException(const std::string& msg)
        : std::runtime_error(msg) {}
};

// 数据加载失败异常
class StorageException : public std::runtime_error {
public:
    explicit StorageException(const std::string& msg)
        : std::runtime_error(msg) {}
};
