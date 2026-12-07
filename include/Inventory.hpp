#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "Product.hpp"

// Holds every product the shop stocks and knows how to persist it.
//
// Items are kept sorted by SKU, which is what makes the binary-search lookup
// used by the POS terminal valid.
class Inventory {
    std::vector<std::unique_ptr<Product>> items_;

public:
    Inventory() = default;

    void add(std::unique_ptr<Product> product);
    Product* find(int sku);                 // linear fallback, used by the CLI
    const Product* find(int sku) const;
    Product* binarySearch(int sku);         // requires the list to be sorted
    bool remove(int sku);

    void sortBySku();
    double totalValue() const;              // stock * unit price
    std::vector<const Product*> lowStock(int threshold) const;
    void printTable(std::ostream& out) const;

    std::size_t load(const std::string& path);   // returns rows read
    void save(const std::string& path) const;

    std::size_t size() const { return items_.size(); }
    const std::vector<std::unique_ptr<Product>>& items() const { return items_; }
};

#endif
