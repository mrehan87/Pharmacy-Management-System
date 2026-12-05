#ifndef ADMIN_H
#define ADMIN_H
#include "Person.h"
#include <string>

// Inheritance: Admin derives from Person.
class Admin : public Person {
private:
    std::string username;
public:
    Admin(const std::string& name, const std::string& username);
    void displayRole() const override; // Polymorphism
};
#endif
