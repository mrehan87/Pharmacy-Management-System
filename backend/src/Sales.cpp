#include "../include/Sales.h"
#include <fstream>
Sales::Sales() : totalAmount(0.0) {}
Sales::Sales(const std::string& id, double total) : invoiceId(id), totalAmount(total) {}
double Sales::calculateTotal(double price, int quantity) const {
    return price * quantity;
}
double Sales::calculateTotal(double price, int quantity, double discount) const {
    return price * quantity * (1.0 - discount / 100.0);
}
void Sales::saveSale(const std::string& filename) const {
    std::ofstream out(filename, std::ios::app);
    if (out) out << invoiceId << '|' << totalAmount << '\n';
}
