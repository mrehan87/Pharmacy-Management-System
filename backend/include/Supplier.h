#ifndef SUPPLIER_H
#define SUPPLIER_H
#include <string>

class Supplier {
private:
    std::string id, name, phone, email;
public:
    Supplier();
    Supplier(const std::string& id, const std::string& name,
             const std::string& phone, const std::string& email);
    std::string getId() const;
    std::string getName() const;
};
#endif
