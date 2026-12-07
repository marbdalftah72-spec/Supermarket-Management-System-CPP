#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <memory>
#include <ostream>
#include <string>

// Abstract base class for everything the supermarket sells.
//
// The three subclasses differ in how the final price is computed and in the
// extra column that is persisted to the CSV inventory file.
class Product {
protected:
    int sku_;
    std::string name_;
    double unit_price_;
    int stock_;

public:
    Product(int sku, std::string name, double unit_price, int stock)
        : sku_(sku), name_(std::move(name)), unit_price_(unit_price), stock_(stock) {}
    virtual ~Product() = default;

    int sku() const { return sku_; }
    const std::string& name() const { return name_; }
    double unitPrice() const { return unit_price_; }
    int stock() const { return stock_; }

    void setPrice(double price) { unit_price_ = price; }
    void addStock(int qty) { stock_ += qty; }

    // Removes qty units if there is enough stock. Returns false otherwise.
    bool takeStock(int qty) {
        if (qty <= 0 || stock_ < qty) return false;
        stock_ -= qty;
        return true;
    }

    virtual std::string category() const = 0;

    // The date the shop believes it is ("YYYY-MM"). Perishable markdowns are
    // computed against it; tests and the demo set it explicitly so results are
    // reproducible instead of depending on the wall clock.
    static std::string& currentDate() {
        static std::string today = "2026-12";
        return today;
    }

    // Price for a quantity, after any category-specific discount.
    virtual double finalPrice(int qty) const { return unit_price_ * qty; }

    // One line for the printed table.
    virtual void describe(std::ostream& out) const;

    // CSV round-trip: sku,name,price,stock,category,extra1,extra2
    virtual std::string toCsv() const;
    static std::unique_ptr<Product> fromCsv(const std::string& line);
};

// Milk, bread: a 30% markdown once the expiry month is close.
class PerishableProduct : public Product {
    std::string expiry_;   // "YYYY-MM"

public:
    PerishableProduct(int sku, std::string name, double unit_price, int stock,
                      std::string expiry)
        : Product(sku, std::move(name), unit_price, stock), expiry_(std::move(expiry)) {}

    const std::string& expiry() const { return expiry_; }
    // True when the item expires in `months` months or sooner, relative to `as_of`.
    bool nearExpiry(const std::string& as_of, int months = 2) const;

    std::string category() const override { return "perishable"; }
    double finalPrice(int qty) const override;
    void describe(std::ostream& out) const override;
    std::string toCsv() const override;
};

// Laptops, headphones: carries a warranty and a serial number.
class ElectronicsProduct : public Product {
    int warranty_months_;
    std::string serial_;

public:
    ElectronicsProduct(int sku, std::string name, double unit_price, int stock,
                       int warranty_months, std::string serial)
        : Product(sku, std::move(name), unit_price, stock),
          warranty_months_(warranty_months), serial_(std::move(serial)) {}

    int warrantyMonths() const { return warranty_months_; }
    const std::string& serial() const { return serial_; }

    std::string category() const override { return "electronics"; }
    void describe(std::ostream& out) const override;
    std::string toCsv() const override;
};

#endif
