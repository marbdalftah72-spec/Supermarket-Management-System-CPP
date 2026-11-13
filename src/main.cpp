#include <iostream>
#include <vector>
#include <memory>
#include "../include/Product.hpp"

int main() {
    std::cout << "===============================================\n";
    std::cout << "   SUPERMARKET MANAGEMENT & POS SYSTEM v2.0    \n";
    std::cout << "   Developed by Ammar Abdelfattah (NINU Eng)   \n";
    std::cout << "===============================================\n";
    
    std::vector<std::unique_ptr<Product>> inventory;
    inventory.push_back(std::make_unique<Product>(101, "Organic Whole Milk", 35.50, 40));
    inventory.push_back(std::make_unique<Product>(102, "Basmati Rice 5kg", 240.00, 25));
    inventory.push_back(std::make_unique<Product>(103, "Virgin Olive Oil 1L", 380.00, 15));

    std::cout << "\nCurrent Active Inventory:\n";
    std::cout << "--------------------------------------------------------\n";
    std::cout << std::left << std::setw(8) << "SKU" << std::setw(25) << "Item Name" << std::setw(12) << "Price (EGP)" << std::setw(10) << "Stock" << "\n";
    std::cout << "--------------------------------------------------------\n";
    for (const auto& item : inventory) {
        item->display();
    }
    std::cout << "--------------------------------------------------------\n";
    std::cout << "\n[System ready. Run with GUI/CLI flags to proceed to POS session.]\n";
    return 0;
}
