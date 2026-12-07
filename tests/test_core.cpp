// Unit tests for the POS core. No framework: each CHECK reports and the
// program exits non-zero if anything failed.
#include <cmath>
#include <iostream>
#include <memory>
#include <string>

#include "Cart.hpp"
#include "Inventory.hpp"
#include "Product.hpp"
#include "User.hpp"

namespace {

int failures = 0;
int checks = 0;

void check(bool condition, const std::string& what) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cout << "FAIL: " << what << '\n';
    }
}

void checkNear(double actual, double expected, const std::string& what) {
    check(std::fabs(actual - expected) < 1e-6,
          what + " (expected " + std::to_string(expected) + ", got " + std::to_string(actual) + ")");
}

Inventory makeInventory() {
    Inventory inventory;
    inventory.add(std::make_unique<PerishableProduct>(1, "Milk", 35.50, 10, "2026-12"));
    inventory.add(std::make_unique<PerishableProduct>(2, "Rice", 240.00, 5, "2028-01"));
    inventory.add(std::make_unique<ElectronicsProduct>(3, "Mouse", 450.00, 4, 24, "SN-1"));
    return inventory;
}

}  // namespace

int main() {
    Product::currentDate() = "2026-12";

    // --- pricing ---------------------------------------------------------
    PerishableProduct milk(1, "Milk", 100.0, 10, "2026-12");
    checkNear(milk.finalPrice(2), 140.0, "near-expiry milk is marked down 30%");
    PerishableProduct rice(2, "Rice", 100.0, 10, "2028-01");
    checkNear(rice.finalPrice(2), 200.0, "fresh rice is full price");
    check(milk.nearExpiry("2026-12", 2), "milk within two months counts as near expiry");
    check(!rice.nearExpiry("2026-12", 2), "rice two years out is not near expiry");

    // --- inventory -------------------------------------------------------
    Inventory inventory = makeInventory();
    check(inventory.size() == 3, "three SKUs loaded");
    check(inventory.binarySearch(2) != nullptr, "binary search finds SKU 2");
    check(inventory.binarySearch(99) == nullptr, "binary search misses SKU 99");
    checkNear(inventory.totalValue(), 35.50 * 10 + 240.0 * 5 + 450.0 * 4,
              "inventory value is stock * price");
    check(inventory.lowStock(5).size() == 2, "two SKUs at or below 5 units");

    // --- cart and checkout ----------------------------------------------
    Cart cart;
    std::string error;
    check(cart.addItem(inventory, 1, 2, error), "adding two milks succeeds");
    check(!cart.addItem(inventory, 2, 99, error), "over-ordering rice is rejected");
    check(!cart.addItem(inventory, 42, 1, error), "unknown SKU is rejected");

    const Receipt receipt = cart.checkout(inventory, 0.14, "tester");
    checkNear(receipt.list_total, 71.0, "list total uses the undiscounted price");
    checkNear(receipt.subtotal, 49.7, "subtotal applies the 30% markdown");
    checkNear(receipt.discount, 21.3, "discount is the difference");
    checkNear(receipt.tax, 49.7 * 0.14, "VAT is charged on the discounted subtotal");
    checkNear(receipt.total, 49.7 * 1.14, "total is subtotal plus VAT");
    check(inventory.find(1)->stock() == 8, "stock was deducted at checkout");
    check(cart.empty(), "cart is cleared after payment");

    // --- stock guards ----------------------------------------------------
    Cart big;
    check(big.addItem(inventory, 1, 8, error), "adding the whole remaining stock works");
    check(!big.addItem(inventory, 1, 1, error), "one more unit is refused");

    // --- persistence -----------------------------------------------------
    inventory.save("build/test_inventory.csv");
    Inventory reloaded;
    const auto rows = reloaded.load("build/test_inventory.csv");
    check(rows == inventory.size(), "same number of rows after a save/load round trip");
    check(reloaded.find(3) != nullptr && reloaded.find(3)->category() == "electronics",
          "electronics row survives the round trip");
    checkNear(reloaded.find(1)->unitPrice(), 35.50, "price survives the round trip");

    // --- role based access ----------------------------------------------
    Cashier cashier("c1");
    Admin admin("a1");
    check(!cashier.canManageInventory(), "cashier cannot manage inventory");
    check(admin.canManageInventory(), "admin can manage inventory");

    std::cout << (failures == 0 ? "ALL TESTS PASSED" : "TESTS FAILED") << " (" << checks
              << " checks, " << failures << " failures)\n";
    return failures == 0 ? 0 : 1;
}
