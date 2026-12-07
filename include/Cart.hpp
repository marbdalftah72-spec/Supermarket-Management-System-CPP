#ifndef CART_HPP
#define CART_HPP

#include <string>
#include <utility>
#include <vector>

#include "Inventory.hpp"

struct ReceiptLine {
    int sku;
    std::string name;
    int qty;
    double charged;      // after any markdown
};

struct Receipt {
    std::vector<ReceiptLine> lines;
    double list_total = 0.0;    // before markdowns
    double subtotal = 0.0;      // after markdowns
    double discount = 0.0;
    double tax = 0.0;
    double total = 0.0;
    std::string cashier;
};

// A shopping basket that turns into a receipt at checkout.
class Cart {
    std::vector<std::pair<int, int>> lines_;   // sku, qty

public:
    bool addItem(const Inventory& inventory, int sku, int qty, std::string& error);
    void clear() { lines_.clear(); }
    bool empty() const { return lines_.empty(); }
    std::size_t size() const { return lines_.size(); }

    // Validates stock, deducts it, and returns the receipt. Throws on shortage.
    Receipt checkout(Inventory& inventory, double tax_rate, const std::string& cashier,
                     const std::string& sales_log = "");
};

#endif
