#ifndef REPORTS_H
#define REPORTS_H
#include <string>

class Reports {
public:
    virtual void generate(const std::string& filename) const;
    virtual ~Reports() = default;
};
#endif
