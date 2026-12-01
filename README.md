# Inventory and Point-of-Sale (POS) Management System

A C++17 console application for managing product inventory, processing shopping carts and checkouts, printing and exporting receipts, viewing transaction history, and generating date-range sales reports with local text-file persistence in ETB.

## Project Structure

```text
pos-inventory-system/
├── Makefile
├── README.md
├── include/            # Class header files (.h)
│   ├── CartItem.h
│   ├── Inventory.h
│   ├── Product.h
│   ├── Receipt.h
│   ├── SalesManager.h
│   └── Transaction.h
├── src/                # Implementation & console menu (main.cpp)
│   ├── Inventory.cpp
│   ├── main.cpp
│   ├── Product.cpp
│   ├── Receipt.cpp
│   ├── SalesManager.cpp
│   └── Transaction.cpp
├── tests/              # Standalone test drivers
│   ├── main_test_inventory.cpp
│   ├── main_test_product.cpp
│   ├── main_test_sales.cpp
│   └── main_test_txn_receipt.cpp
├── build/              # Compiled object files and binaries
└── data/               # Persisted inventory, transactions, and receipts
    ├── inventory.txt
    └── transactions.txt