#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>
#include <iostream>
#include <iomanip>

class Product {
protected:
    int id;
    std::string name;
    double price;
    int quantity;

public:
    Product(int p_id, std::string p_name, double p_price, int p_qty)
        : id(p_id), name(p_name), price(p_price), quantity(p_qty) {}

    virtual ~Product() = default;

    int getId() const { return id; }
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }

    void setPrice(double p) { price = p; }
    void addQuantity(int q) { quantity += q; }
    bool deductQuantity(int q) {
        if (quantity >= q) {
            quantity -= q;
            return true;
        }
        return false;
    }

    virtual double calculateFinalPrice() const {
        return price;
    }

    virtual void display() const {
        std::cout << std::left << std::setw(8) << id 
                  << std::setw(25) << name 
                  << std::setw(12) << price 
                  << std::setw(10) << quantity << "\n";
    }
};

#endif
