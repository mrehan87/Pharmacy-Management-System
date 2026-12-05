#ifndef PERSON_H
#define PERSON_H
#include <string>

// Abstract base class: demonstrates abstraction.
class Person {
protected:
    std::string name;
public:
    explicit Person(const std::string& name) : name(name) {}
    virtual void displayRole() const = 0;
    virtual ~Person() = default;
};
#endif
