#pragma once
#include <string>
class Order; // 前置声明
class User {
protected:
    std::string username;
    std::string password;
public:
    User(const std::string& name, const std::string& pwd);
    virtual ~User() = default;
    virtual void showMenu() = 0;
    virtual bool canViewOrder(const Order& o) const { return false; }
    std::string getUsername() const { return username; }
    bool checkPassword(const std::string& pwd) const;
};
