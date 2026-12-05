#include "../include/Supplier.h"
Supplier::Supplier() = default;
Supplier::Supplier(const std::string& id, const std::string& name,
                   const std::string& phone, const std::string& email)
    : id(id), name(name), phone(phone), email(email) {}
std::string Supplier::getId() const { return id; }
std::string Supplier::getName() const { return name; }
