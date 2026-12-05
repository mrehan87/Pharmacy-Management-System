
#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <string>
#include "Medicine.h"

class Inventory {
private:
    std::vector<Medicine> medicines;

public:
    // Add medicine
    void addMedicine(const Medicine& medicine);

    // Remove medicine
    bool removeMedicine(const std::string& id);

    // Search medicine by ID
    Medicine* searchMedicine(const std::string& id);

    // Search medicine by name
    Medicine* searchMedicine(const char* name);

    // Get all medicines
    std::vector<Medicine> getAllMedicines() const;

    // Update medicine details
    bool updateMedicine(
        const std::string& id,
        const std::string& name,
        const std::string& category,
        int quantity,
        double price,
        int minimumStock,
        const std::string& expiryDate,
        const std::string& supplier
    );

    // File handling
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const;
};

#endif
