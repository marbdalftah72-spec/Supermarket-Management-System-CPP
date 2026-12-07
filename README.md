# 🛒 Supermarket Management & POS System in C++17

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg?logo=c%2B%2B)](https://isocpp.org/)
[![Build](https://img.shields.io/badge/build-make-brightgreen.svg)](#build-and-run)
[![Tests](https://img.shields.io/badge/tests-26%20checks%20passing-brightgreen.svg)](#tests)
[![Dependencies](https://img.shields.io/badge/dependencies-none%20beyond%20the%20STL-lightgrey.svg)](#build-and-run)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

A working point-of-sale terminal for a small supermarket: a product hierarchy with
perishable and electronics behaviour, a persistent inventory, a cart that prices and
deducts stock, a printed receipt with VAT, and role-based access so only a manager can
change prices or restock.

Written for the *Data Structures & Object-Oriented Programming* course at the Faculty of
Engineering, New Ismailia National University (NINU) — **Ammar Abdelfattah**.

It builds with `make` and needs nothing but a C++17 compiler.

---

## Build and run

```bash
git clone https://github.com/marbdalftah72-spec/Supermarket-Management-System-CPP.git
cd Supermarket-Management-System-CPP
make            # builds build/supermarket and build/tests
make test       # 26 checks
make run        # interactive terminal
```

## A real session

The terminal reads one command per line, so a session can be piped in. This is the actual
output of the run below (`printf ... | ./build/supermarket`), not a mock-up:

```text
$ printf 'list\nsell 101 2\nsell 106 3\nsell 105 1\npay\nlogin admin\nrestock 105 12\nlow 10\nquit\n' | ./build/supermarket
loaded 6 SKUs from data/products.csv
SUPERMARKET POS — logged in as cashier (counter-1)
SKU   ITEM                        PRICE     STOCK  TYPE          NOTES
------------------------------------------------------------------------------------------
101   Organic Whole Milk 1L       35.50     40     perishable    exp 2027-01 (-30%)
102   Basmati Rice 5kg            240.00    25     perishable    exp 2027-09
103   Virgin Olive Oil 1L         380.00    15     perishable    exp 2028-03
104   Wireless Mouse              450.00    12     electronics   warranty 24m  sn SN-WM-4471
105   USB-C Charger 65W           720.00    8      electronics   warranty 12m  sn SN-UC-9021
106   Baladi Bread Pack           12.00     60     perishable    exp 2026-12 (-30%)
------------------------------------------------------------------------------------------
inventory value: 25000.00 EGP across 6 SKUs
added 2 x SKU 101 to cart
added 3 x SKU 106 to cart
added 1 x SKU 105 to cart

---- RECEIPT ------------------------------------------
ITEM                        QTY   CHARGED
Organic Whole Milk 1L       2     49.70
Baladi Bread Pack           3     25.20
USB-C Charger 65W           1     720.00
------------------------------------------------------
                            list price:    827.00
                              markdown:     32.10
                              subtotal:    794.90
                               VAT 14%:    111.29
                                 TOTAL:    906.19
                               cashier: counter-1

now admin (manager)
restocked SKU 105 to 19 units
0 SKU(s) at or below 10 units
bye
```

Two milks at 35.50 and three bread packs at 12.00 are both near expiry, so the 30% markdown
takes 32.10 off the 827.00 list price; VAT is charged on the discounted 794.90.

## Commands

| Command | What it does |
|---|---|
| `list` | print the inventory table and its total value |
| `sell <sku> <qty>` | add to the cart, validating stock |
| `cart` | show how many lines are in the cart |
| `pay` | check out: price it, deduct stock, print the receipt, append to `data/sales.csv` |
| `login admin` / `login cashier` | switch role (only an admin may restock or reprice) |
| `restock <sku> <qty>` | add units to a SKU |
| `price <sku> <value>` | change a SKU's unit price |
| `low <threshold>` | list SKUs at or below a stock threshold |
| `save` / `quit` | write the inventory back to `data/products.csv` |

## Design

```
Product (abstract)                 Inventory            Cart
├── PerishableProduct  expiry      ├── sorted by SKU    ├── addItem (stock check)
│     finalPrice() -30% near expiry├── binarySearch     ├── checkout -> Receipt
└── ElectronicsProduct warranty    ├── totalValue()     └── writes data/sales.csv
      serial number                ├── lowStock(n)
                                   └── load() / save()  User (abstract)
                                                        ├── Cashier (sell only)
                                                        └── Admin   (sell + manage)
```

- **Encapsulation** — price and stock are private, mutated only through `setPrice`,
  `addStock` and `takeStock`, and `takeStock` refuses to go negative.
- **Inheritance and polymorphism** — `Product::finalPrice()` is virtual, so the cart prices
  a perishable and an electronics item through the same call.
- **Data structures** — the inventory is kept sorted by SKU so `binarySearch` is valid;
  `lowStock` is a filtered scan.
- **Persistence** — `data/products.csv` is a plain CSV with a category column and two
  category-specific columns (`sku,name,price,stock,category,extra1,extra2`), so a
  `PerishableProduct` reloads with its expiry and an `ElectronicsProduct` with its warranty
  and serial. Checkouts append to `data/sales.csv`.

## Tests

```bash
make test
# ALL TESTS PASSED (26 checks, 0 failures)
```

The test binary (`tests/test_core.cpp`) checks, with no external framework:

- perishable markdown (30% near expiry, full price otherwise) and the near-expiry test itself
- inventory value, binary search hit and miss, low-stock filtering
- cart rejections: unknown SKU, quantity above stock, repeated adds of the same SKU
- receipt arithmetic: list total, markdown, subtotal, 14% VAT, total
- stock deduction at checkout and the cart being emptied afterwards
- a CSV save/load round trip that preserves category, price and electronics metadata
- role-based access for `Cashier` and `Admin`

## Notes and limitations

- The demo is deterministic because `Product::currentDate()` is a settable value rather
  than the wall clock; the shop believes it is December 2026. That keeps the markdown
  tests stable.
- Stock is deducted at `pay`, not when an item is added to the cart, so an abandoned cart
  never loses stock.
- Payment is assumed to be cash: the terminal prints a total and logs the sale; there is no
  card integration.
- The inventory is a flat file, not a database. Concurrent terminals would need locking.

## License

MIT — see [LICENSE](LICENSE).
