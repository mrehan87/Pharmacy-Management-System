#ifndef SALES_H
#define SALES_H
#include <string>

class Sales {
private:
    std::string invoiceId;
    double totalAmount;
public:
    Sales();
    Sales(const std::string& invoiceId, double totalAmount);
    double calculateTotal(double price, int quantity) const;
    double calculateTotal(double price, int quantity, double discount) const; // Overloading
    void saveSale(const std::string& filename) const;
};
#endif
