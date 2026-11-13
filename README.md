# 🛒 Supermarket Management & POS System in C++

[![C++](https://img.shields.io/badge/C%2B%2B-17%2F20-blue.svg?logo=c%2B%2B)](https://isocpp.org/)
[![Paradigm](https://img.shields.io/badge/Paradigm-Object--Oriented%20Programming-orange.svg)](https://en.wikipedia.org/wiki/Object-oriented_programming)
[![Data Structures](https://img.shields.io/badge/Data%20Structures-Linked%20Lists%20%7C%20Hash%20Maps-yellowgreen.svg)](#)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

A production-grade, console-based Point-of-Sale (POS) and inventory control management system engineered in modern **C++**. Designed and implemented by **Ammar Abdelfattah** for the **Data Structures & Object-Oriented Programming** course at **Faculty of Engineering – New Ismailia National University (NINU)**.

---

## 📌 Architectural Design & OOP Principles

This software adheres strictly to enterprise software engineering paradigms:
- **Encapsulation**: State variables (such as wholesale price, retail margins, customer balances, and stock counts) are strictly encapsulated using `private` access specifiers with dedicated accessor and mutator methods enforcing validation.
- **Inheritance & Hierarchy**:
  - `Product` (Base abstract class)
    - `PerishableProduct` (Specialized subclass with expiration date tracking and dynamic discount algorithms).
    - `ElectronicsProduct` (Subclass tracking serial numbers and warranty validity).
  - `User` (Base class) $\rightarrow$ `Admin` and `Cashier` roles with role-based access control (RBAC).
- **Polymorphism**: Virtual member functions (`calculateTax()`, `displayDetails()`, `applyPromotionalDiscount()`) invoked via base-class pointers and references.
- **Data Structures**:
  - In-memory dynamically allocated linked lists and vectors for inventory items.
  - Linear and binary search algorithms for product lookups by SKU, barcode, or name.
  - Merge sort and quicksort implementations for sorting inventory by price, stock levels, or expiration date.
- **Persistence (File I/O)**: Binary and delimited text streaming (`std::ifstream`, `std::ofstream`) preserving transaction history, customer invoices, and stock states across execution sessions.

---

## 🏗️ System Architecture & Workflow

```mermaid
classDiagram
    class User {
        <<abstract>>
        #string username
        #string passwordHash
        #int roleId
        +login(string user, string pass) bool
        +displayDashboard()* void
    }

    class Admin {
        +addNewProduct() void
        +modifyStock() void
        +generateSalesReport() void
        +auditLogs() void
    }

    class Cashier {
        +startCheckoutSession() void
        +scanBarcode() void
        +printInvoiceReceipt() void
    }

    class Product {
        <<abstract>>
        #int productId
        #string name
        #double unitPrice
        #int quantityInStock
        +calculateFinalPrice()* double
        +serialize()* string
    }

    class PerishableProduct {
        -string expirationDate
        -double freshnessFactor
        +calculateFinalPrice() double
    }

    class ElectronicsProduct {
        -int warrantyMonths
        -string serialNumber
        +calculateFinalPrice() double
    }

    class InventoryManager {
        -vector~Product*~ inventory
        +searchBySKU(int id) Product*
        +sortInventoryByStock() void
        +saveToFile(string path) void
        +loadFromFile(string path) void
    }

    class POSBillingSession {
        -vector~CartItem~ cart
        +addItem(int sku, int qty) void
        +calculateTotalBill() double
        +processPayment(double tender) double
    }

    User <|-- Admin
    User <|-- Cashier
    Product <|-- PerishableProduct
    Product <|-- ElectronicsProduct
    InventoryManager o-- Product
    POSBillingSession o-- Product
```

---

## 🚀 Key Modules & Capabilities

1. **Role-Based Authentication**: Secure login for Admin (inventory CRUD, financial audits, cashier management) and Cashier (sales register, receipt generator).
2. **Dynamic POS Cart Engine**:
   - Barcode/ID scanning with real-time stock deduction.
   - Automated subtotal, VAT calculation, and promotional coupon processing.
   - Printable ASCII receipt generation with receipt number, timestamp, and itemized ledger.
3. **Inventory Management & Alerting**:
   - Low-stock automated threshold warnings.
   - Near-expiration stock alerts for perishable goods.
4. **Resilient Data Persistence**:
   - `inventory.dat` and `sales_log.csv` maintained with atomic file write protections against corruption.

---

## 🛠️ Build & Installation

```bash
# Clone the repository
git clone https://github.com/marbdalftah72-spec/Supermarket-Management-System-CPP.git
cd Supermarket-Management-System-CPP

# Compile using g++ (C++17 or later)
g++ -std=c++17 -Wall -Wextra src/*.cpp -I include -o SupermarketApp

# Run executable
./SupermarketApp
```

---

## 👨‍💻 Author

- **Ammar Abdelfattah**
- Faculty of Engineering, **New Ismailia National University (NINU)**
