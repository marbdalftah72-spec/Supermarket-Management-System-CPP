// Supermarket Management & POS terminal.
//
// The terminal is line-oriented so a session can be scripted:
//   list | sell <sku> <qty> | cart | pay | restock <sku> <qty> |
//   price <sku> <value> | low <threshold> | login <cashier|admin> | save | quit
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "Cart.hpp"
#include "Inventory.hpp"
#include "Product.hpp"
#include "User.hpp"

namespace {

constexpr double kTaxRate = 0.14;   // Egyptian VAT
const char* kInventoryPath = "data/products.csv";
const char* kSalesPath = "data/sales.csv";

void printReceipt(const Receipt& receipt) {
    std::cout << "\n---- RECEIPT ------------------------------------------\n";
    std::cout << std::left << std::setw(28) << "ITEM" << std::setw(6) << "QTY" << "CHARGED\n";
    for (const auto& line : receipt.lines) {
        std::cout << std::left << std::setw(28) << line.name << std::setw(6) << line.qty
                  << std::fixed << std::setprecision(2) << line.charged << '\n';
    }
    std::cout << "------------------------------------------------------\n";
    std::cout << std::right << std::setw(40) << "list price: " << std::setw(9)
              << std::fixed << std::setprecision(2) << receipt.list_total << '\n';
    if (receipt.discount > 0.0) {
        std::cout << std::setw(40) << "markdown: " << std::setw(9) << receipt.discount << '\n';
    }
    std::cout << std::setw(40) << "subtotal: " << std::setw(9) << receipt.subtotal << '\n';
    std::cout << std::setw(40) << "VAT 14%: " << std::setw(9) << receipt.tax << '\n';
    std::cout << std::setw(40) << "TOTAL: " << std::setw(9) << receipt.total << '\n';
    std::cout << std::setw(40) << "cashier: " << std::setw(9) << receipt.cashier << "\n\n";
}

}  // namespace

int main() {
    Inventory inventory;
    try {
        const auto rows = inventory.load(kInventoryPath);
        std::cout << "loaded " << rows << " SKUs from " << kInventoryPath << '\n';
    } catch (const std::exception& e) {
        std::cout << "could not load inventory: " << e.what() << '\n';
        return 1;
    }

    std::unique_ptr<User> user = std::make_unique<Cashier>("counter-1");
    Cart cart;
    std::cout << "SUPERMARKET POS — logged in as " << user->role() << " (" << user->name()
              << ")\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string command;
        in >> command;
        if (command.empty() || command[0] == '#') continue;

        try {
            if (command == "list") {
                inventory.printTable(std::cout);
            } else if (command == "login") {
                std::string role;
                in >> role;
                if (role == "admin") {
                    user = std::make_unique<Admin>("manager");
                } else {
                    user = std::make_unique<Cashier>("counter-1");
                }
                std::cout << "now " << user->role() << " (" << user->name() << ")\n";
            } else if (command == "sell") {
                int sku = 0, qty = 0;
                in >> sku >> qty;
                std::string error;
                if (cart.addItem(inventory, sku, qty, error)) {
                    std::cout << "added " << qty << " x SKU " << sku << " to cart\n";
                } else {
                    std::cout << "rejected: " << error << '\n';
                }
            } else if (command == "cart") {
                std::cout << cart.size() << " line(s) in cart\n";
            } else if (command == "pay") {
                if (cart.empty()) {
                    std::cout << "cart is empty\n";
                } else {
                    const Receipt receipt =
                        cart.checkout(inventory, kTaxRate, user->name(), kSalesPath);
                    printReceipt(receipt);
                }
            } else if (command == "restock" || command == "price") {
                if (!user->canManageInventory()) {
                    std::cout << "denied: " << user->role() << " cannot change inventory\n";
                    continue;
                }
                int sku = 0;
                in >> sku;
                Product* product = inventory.binarySearch(sku);
                if (product == nullptr) {
                    std::cout << "no such SKU: " << sku << '\n';
                    continue;
                }
                if (command == "restock") {
                    int qty = 0;
                    in >> qty;
                    product->addStock(qty);
                    std::cout << "restocked SKU " << sku << " to " << product->stock() << " units\n";
                } else {
                    double value = 0.0;
                    in >> value;
                    product->setPrice(value);
                    std::cout << "SKU " << sku << " now " << std::fixed << std::setprecision(2)
                              << value << " EGP\n";
                }
            } else if (command == "low") {
                int threshold = 0;
                in >> threshold;
                const auto items = inventory.lowStock(threshold);
                std::cout << items.size() << " SKU(s) at or below " << threshold << " units\n";
                for (const auto* item : items) {
                    std::cout << "  " << item->sku() << "  " << item->name() << "  "
                              << item->stock() << " left\n";
                }
            } else if (command == "save") {
                inventory.save(kInventoryPath);
                std::cout << "inventory saved to " << kInventoryPath << '\n';
            } else if (command == "quit") {
                inventory.save(kInventoryPath);
                std::cout << "bye\n";
                return 0;
            } else {
                std::cout << "unknown command: " << command << '\n';
            }
        } catch (const std::exception& e) {
            std::cout << "error: " << e.what() << '\n';
        }
    }
    inventory.save(kInventoryPath);
    return 0;
}
