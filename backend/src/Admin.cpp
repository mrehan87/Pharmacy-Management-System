#include "../include/Admin.h"
#include <iostream>
Admin::Admin(const std::string& name, const std::string& username)
    : Person(name), username(username) {}
void Admin::displayRole() const {
    std::cout << "Administrator: " << name << " (" << username << ")\\n";
}
