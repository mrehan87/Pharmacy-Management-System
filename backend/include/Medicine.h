
#ifndef MEDICINE_H
#define MEDICINE_H

#include <string>

class Medicine
{
private:
    std::string id;
    std::string name;
    std::string category;
    int quantity;
    double price;
    int minimumStock;
    std::string expiryDate;
    std::string supplier;

public:
    Medicine();

    Medicine(const std::string &id, const std::string &name,
             const std::string &category, int quantity, double price,
             int minimumStock, const std::string &expiryDate,
             const std::string &supplier);

    ~Medicine();

    // Getter functions
    std::string getId() const;
    std::string getName() const;
    int getQuantity() const;
    double getPrice() const;
    std::string getCategory() const;
    int getMinimumStock() const;
    std::string getExpiryDate() const;
    std::string getSupplier() const;

    // Update quantity
    void setQuantity(int quantity);

    // Update complete medicine details
    void updateDetails(
        const std::string& name,
        const std::string& category,
        int quantity,
        double price,
        int minimumStock,
        const std::string& expiryDate,
        const std::string& supplier
    );

    // Display medicine
    void display() const;
};

#endif
