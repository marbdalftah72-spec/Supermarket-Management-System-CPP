#include "Product.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {

std::vector<std::string> split(const std::string& line, char sep = ',') {
    std::vector<std::string> parts;
    std::string current;
    for (char c : line) {
        if (c == sep) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(c);
        }
    }
    parts.push_back(current);
    return parts;
}

// "YYYY-MM" plus `months`, clamped to December of the same year at worst.
std::string addMonths(const std::string& yyyymm, int months) {
    int year = std::stoi(yyyymm.substr(0, 4));
    int month = std::stoi(yyyymm.substr(5, 2));
    month += months;
    while (month > 12) {
        month -= 12;
        ++year;
    }
    std::ostringstream out;
    out << year << '-' << std::setw(2) << std::setfill('0') << month;
    return out.str();
}

}  // namespace

void Product::describe(std::ostream& out) const {
    out << std::left << std::setw(6) << sku_ << std::setw(28) << name_ << std::setw(10)
        << std::fixed << std::setprecision(2) << unit_price_ << std::setw(7) << stock_
        << std::setw(14) << category();
}

std::string Product::toCsv() const {
    std::ostringstream out;
    out << sku_ << ',' << name_ << ',' << std::fixed << std::setprecision(2) << unit_price_
        << ',' << stock_ << ',' << category() << ",,";
    return out.str();
}

double PerishableProduct::finalPrice(int qty) const {
    // Markdown applies when the batch is within two months of its expiry month.
    const bool discounted = nearExpiry(currentDate(), 2);
    const double factor = discounted ? 0.70 : 1.0;
    return unit_price_ * qty * factor;
}

bool PerishableProduct::nearExpiry(const std::string& as_of, int months) const {
    return expiry_ <= addMonths(as_of, months);
}

void PerishableProduct::describe(std::ostream& out) const {
    Product::describe(out);
    out << "exp " << expiry_;
    if (nearExpiry(currentDate(), 2)) out << " (-30%)";
    out << '\n';
}

std::string PerishableProduct::toCsv() const {
    std::ostringstream out;
    out << sku_ << ',' << name_ << ',' << std::fixed << std::setprecision(2) << unit_price_
        << ',' << stock_ << ",perishable," << expiry_ << ',';
    return out.str();
}

void ElectronicsProduct::describe(std::ostream& out) const {
    Product::describe(out);
    out << "warranty " << warranty_months_ << "m  sn " << serial_ << '\n';
}

std::string ElectronicsProduct::toCsv() const {
    std::ostringstream out;
    out << sku_ << ',' << name_ << ',' << std::fixed << std::setprecision(2) << unit_price_
        << ',' << stock_ << ",electronics," << warranty_months_ << ',' << serial_;
    return out.str();
}

std::unique_ptr<Product> Product::fromCsv(const std::string& line) {
    const auto f = split(line);
    if (f.size() < 5) throw std::runtime_error("malformed inventory line: " + line);
    const int sku = std::stoi(f[0]);
    const std::string name = f[1];
    const double price = std::stod(f[2]);
    const int stock = std::stoi(f[3]);
    const std::string kind = f[4];
    if (kind == "perishable") {
        return std::make_unique<PerishableProduct>(sku, name, price, stock, f.size() > 5 ? f[5] : "2027-01");
    }
    if (kind == "electronics") {
        const int warranty = f.size() > 5 && !f[5].empty() ? std::stoi(f[5]) : 12;
        const std::string serial = f.size() > 6 ? f[6] : "N/A";
        return std::make_unique<ElectronicsProduct>(sku, name, price, stock, warranty, serial);
    }
    throw std::runtime_error("unknown product category: " + kind);
}
