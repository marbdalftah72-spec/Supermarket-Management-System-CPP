#ifndef USER_HPP
#define USER_HPP

#include <string>

// Role-based access control: only an Admin may change prices or add stock.
class User {
protected:
    std::string name_;

public:
    explicit User(std::string name) : name_(std::move(name)) {}
    virtual ~User() = default;

    const std::string& name() const { return name_; }
    virtual std::string role() const = 0;
    virtual bool canManageInventory() const = 0;
};

class Cashier : public User {
public:
    explicit Cashier(std::string name) : User(std::move(name)) {}
    std::string role() const override { return "cashier"; }
    bool canManageInventory() const override { return false; }
};

class Admin : public User {
public:
    explicit Admin(std::string name) : User(std::move(name)) {}
    std::string role() const override { return "admin"; }
    bool canManageInventory() const override { return true; }
};

#endif
