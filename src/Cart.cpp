#include "Cart.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

bool Cart::addItem(const Inventory& inventory, int sku, int qty, std::string& error) {
    if (qty <= 0) {
        error = "quantity must be positive";
        return false;
    }
    const Product* product = inventory.find(sku);
    if (product == nullptr) {
        error = "no such SKU: " + std::to_string(sku);
        return false;
    }
    int already = 0;
    for (const auto& line : lines_) {
        if (line.first == sku) already += line.second;
    }
    if (product->stock() < already + qty) {
        error = "only " + std::to_string(product->stock() - already) + " left for SKU " +
                std::to_string(sku);
        return false;
    }
    lines_.emplace_back(sku, qty);
    return true;
}

Receipt Cart::checkout(Inventory& inventory, double tax_rate, const std::string& cashier,
                       const std::string& sales_log) {
    Receipt receipt;
    receipt.cashier = cashier;

    for (const auto& [sku, qty] : lines_) {
        Product* product = inventory.find(sku);
        if (product == nullptr) throw std::runtime_error("SKU vanished: " + std::to_string(sku));
        if (product->stock() < qty) {
            throw std::runtime_error("insufficient stock for SKU " + std::to_string(sku));
        }
        const double list_price = product->unitPrice() * qty;
        const double charged = product->finalPrice(qty);
        product->takeStock(qty);
        receipt.lines.push_back({sku, product->name(), qty, charged});
        receipt.list_total += list_price;
        receipt.subtotal += charged;
    }

    receipt.discount = receipt.list_total - receipt.subtotal;
    receipt.tax = receipt.subtotal * tax_rate;
    receipt.total = receipt.subtotal + receipt.tax;

    if (!sales_log.empty()) {
        std::ofstream out(sales_log, std::ios::app);
        if (out) {
            out << std::fixed << std::setprecision(2);
            for (const auto& line : receipt.lines) {
                out << line.sku << ',' << line.qty << ',' << line.charged << ',' << cashier
                    << '\n';
            }
        }
    }
    clear();
    return receipt;
}
