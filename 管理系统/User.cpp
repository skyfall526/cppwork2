#include "User.h"
User::User(const std::string& name, const std::string& pwd) : username(name), password(pwd) {}
bool User::checkPassword(const std::string& pwd) const { return password == pwd; }
