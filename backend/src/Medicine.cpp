
#include "../include/Medicine.h"
#include <iostream>

Medicine::Medicine()
    : quantity(0), price(0.0), minimumStock(0) {}

Medicine::Medicine(const std::string &id, const std::string &name,
                   const std::string &category, int quantity, double price,
                   int minimumStock, const std::string &expiryDate,
                   const std::string &supplier)
    : id(id), name(name), category(category), quantity(quantity),
      price(price), minimumStock(minimumStock),
      expiryDate(expiryDate), supplier(supplier) {}

Medicine::~Medicine() = default;

// Getter functions
std::string Medicine::getId() const {
    return id;
}

std::string Medicine::getName() const {
    return name;
}

int Medicine::getQuantity() const {
    return quantity;
}

double Medicine::getPrice() const {
    return price;
}

std::string Medicine::getCategory() const {
    return category;
}

int Medicine::getMinimumStock() const {
    return minimumStock;
}

std::string Medicine::getExpiryDate() const {
    return expiryDate;
}

std::string Medicine::getSupplier() const {
    return supplier;
}

// Update quantity
void Medicine::setQuantity(int value) {
    if (value >= 0) {
        quantity = value;
    }
}

// Update complete medicine details
void Medicine::updateDetails(
    const std::string& newName,
    const std::string& newCategory,
    int newQuantity,
    double newPrice,
    int newMinimumStock,
    const std::string& newExpiryDate,
    const std::string& newSupplier
) {
    if (newQuantity < 0 || newPrice < 0 || newMinimumStock < 0) {
        return;
    }

    name = newName;
    category = newCategory;
    quantity = newQuantity;
    price = newPrice;
    minimumStock = newMinimumStock;
    expiryDate = newExpiryDate;
    supplier = newSupplier;
}

// Display medicine
void Medicine::display() const {
    std::cout << id << " | " << name
              << " | Qty: " << quantity << '\n';
}
