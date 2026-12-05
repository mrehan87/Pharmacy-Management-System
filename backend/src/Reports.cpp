#include "../include/Reports.h"
#include <fstream>
void Reports::generate(const std::string& filename) const {
    std::ofstream out(filename);
    if (out) out << "Pharmacy inventory report\\n";
}
