
#include "../include/Inventory.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// Add medicine
void Inventory::addMedicine(const Medicine& medicine) {
    if (searchMedicine(medicine.getId()) != nullptr) {
        cout << "Medicine already exists!\n";
        return;
    }

    medicines.push_back(medicine);
    cout << "Medicine added successfully!\n";
}

// Remove medicine
bool Inventory::removeMedicine(const string& id) {
    auto it = remove_if(
        medicines.begin(),
        medicines.end(),
        [&id](const Medicine& m) {
            return m.getId() == id;
        }
    );

    if (it == medicines.end()) {
        return false;
    }

    medicines.erase(it, medicines.end());
    return true;
}

// Search medicine by ID
Medicine* Inventory::searchMedicine(const string& id) {
    for (auto& medicine : medicines) {
        if (medicine.getId() == id) {
            return &medicine;
        }
    }

    return nullptr;
}

// Search medicine by name
Medicine* Inventory::searchMedicine(const char* name) {
    for (auto& medicine : medicines) {
        if (medicine.getName() == name) {
            return &medicine;
        }
    }

    return nullptr;
}

// Get all medicines
vector<Medicine> Inventory::getAllMedicines() const {
    return medicines;
}

// Update medicine
bool Inventory::updateMedicine(
    const string& id,
    const string& name,
    const string& category,
    int quantity,
    double price,
    int minimumStock,
    const string& expiryDate,
    const string& supplier
) {
    Medicine* medicine = searchMedicine(id);

    if (medicine == nullptr) {
        cout << "Medicine not found!\n";
        return false;
    }

    if (quantity < 0 || price < 0 || minimumStock < 0) {
        cout << "Invalid medicine details!\n";
        return false;
    }

    medicine->updateDetails(
        name,
        category,
        quantity,
        price,
        minimumStock,
        expiryDate,
        supplier
    );

    cout << "Medicine updated successfully!\n";
    return true;
}

// Load medicines from file
void Inventory::loadFromFile(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Could not open medicine file.\n";
        return;
    }

    medicines.clear();

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string id, name, category;
        string quantityText, priceText, minimumStockText;
        string expiryDate, supplier;

        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, category, '|') ||
            !getline(ss, quantityText, '|') ||
            !getline(ss, priceText, '|') ||
            !getline(ss, minimumStockText, '|') ||
            !getline(ss, expiryDate, '|') ||
            !getline(ss, supplier)) {
            continue;
        }

        try {
            Medicine medicine(
                id,
                name,
                category,
                stoi(quantityText),
                stod(priceText),
                stoi(minimumStockText),
                expiryDate,
                supplier
            );

            medicines.push_back(medicine);
        }
        catch (...) {
            cout << "Invalid medicine record skipped.\n";
        }
    }

    file.close();
    cout << "Medicine records loaded successfully.\n";
}

// Save medicines to file
void Inventory::saveToFile(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Could not save medicine records.\n";
        return;
    }

    for (const auto& medicine : medicines) {
        file << medicine.getId() << '|'
             << medicine.getName() << '|'
             << medicine.getCategory() << '|'
             << medicine.getQuantity() << '|'
             << medicine.getPrice() << '|'
             << medicine.getMinimumStock() << '|'
             << medicine.getExpiryDate() << '|'
             << medicine.getSupplier() << '\n';
    }

    file.close();
    cout << "Medicine records saved successfully.\n";
}
