#include "Inventory.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <stdexcept>

void Inventory::add(std::unique_ptr<Product> product) {
    if (find(product->sku()) != nullptr) {
        throw std::runtime_error("duplicate SKU: " + std::to_string(product->sku()));
    }
    items_.push_back(std::move(product));
    sortBySku();
}

void Inventory::sortBySku() {
    std::sort(items_.begin(), items_.end(),
              [](const std::unique_ptr<Product>& a, const std::unique_ptr<Product>& b) {
                  return a->sku() < b->sku();
              });
}

Product* Inventory::find(int sku) {
    for (auto& item : items_) {
        if (item->sku() == sku) return item.get();
    }
    return nullptr;
}

const Product* Inventory::find(int sku) const {
    for (const auto& item : items_) {
        if (item->sku() == sku) return item.get();
    }
    return nullptr;
}

Product* Inventory::binarySearch(int sku) {
    auto it = std::lower_bound(
        items_.begin(), items_.end(), sku,
        [](const std::unique_ptr<Product>& p, int value) { return p->sku() < value; });
    if (it != items_.end() && (*it)->sku() == sku) return it->get();
    return nullptr;
}

bool Inventory::remove(int sku) {
    auto it = std::find_if(items_.begin(), items_.end(),
                           [sku](const std::unique_ptr<Product>& p) { return p->sku() == sku; });
    if (it == items_.end()) return false;
    items_.erase(it);
    return true;
}

double Inventory::totalValue() const {
    double total = 0.0;
    for (const auto& item : items_) total += item->unitPrice() * item->stock();
    return total;
}

std::vector<const Product*> Inventory::lowStock(int threshold) const {
    std::vector<const Product*> out;
    for (const auto& item : items_) {
        if (item->stock() <= threshold) out.push_back(item.get());
    }
    return out;
}

void Inventory::printTable(std::ostream& out) const {
    out << std::left << std::setw(6) << "SKU" << std::setw(28) << "ITEM" << std::setw(10)
        << "PRICE" << std::setw(7) << "STOCK" << std::setw(14) << "TYPE" << "NOTES\n";
    out << std::string(90, '-') << '\n';
    for (const auto& item : items_) item->describe(out);
    out << std::string(90, '-') << '\n';
    out << "inventory value: " << std::fixed << std::setprecision(2) << totalValue()
        << " EGP across " << items_.size() << " SKUs\n";
}

std::size_t Inventory::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open inventory file: " + path);
    items_.clear();
    std::string line;
    std::size_t rows = 0;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        items_.push_back(Product::fromCsv(line));
        ++rows;
    }
    sortBySku();
    return rows;
}

void Inventory::save(const std::string& path) const {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("cannot write inventory file: " + path);
    for (const auto& item : items_) out << item->toCsv() << '\n';
}
