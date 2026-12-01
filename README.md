# Inventory and Point-of-Sale (POS) Management System

A C++17 console application for managing product inventory, processing shopping carts and checkouts, printing and exporting receipts, viewing transaction history, and generating date-range sales reports with local text-file persistence in ETB.

## Project Structure

```text
pos-inventory-system/
├── Makefile
├── README.md
├── include/                 # Class header files (.h)
│   ├── CartItem.h
│   ├── Inventory.h
│   ├── Product.h
│   ├── Receipt.h
│   ├── SalesManager.h
│   └── Transaction.h
├── src/                     # Source and implementation files (.cpp)
│   ├── Inventory.cpp
│   ├── main.cpp
│   ├── Product.cpp
│   ├── Receipt.cpp
│   ├── SalesManager.cpp
│   └── Transaction.cpp
├── tests/                   # Standalone test drivers
│   ├── main_test_inventory.cpp
│   ├── main_test_product.cpp
│   ├── main_test_sales.cpp
│   └── main_test_txn_receipt.cpp
├── build/                   # Compiled object files and executables
├── inventory.txt            # Persistent inventory data
└── transactions.txt         # Persistent transaction history
```

## Core Classes

- **Product:** Holds product attributes (ID, name, price, quantity), validates updates, and adjusts stock levels.

- **Inventory:** Manages stored products, ID and keyword search, low-stock alerts, total stock value calculation, and `inventory.txt` persistence.

- **CartItem:** Stores item line details (`productId`, `productName`, `unitPrice`, `quantity`) and computes line subtotals.

- **Transaction:** Records a finalized sale's ID, timestamp, purchased item snapshots, total units sold, and total amount.

- **Receipt:** Formats receipts in ETB for terminal output and text-file saving.

- **SalesManager:** Handles active cart operations, stock validation, checkout deduction, transaction history, sales reports, and `transactions.txt` persistence.

## Building and Running

### Using Make

Run these commands from the project root directory:

```bash
make        # Build the executable into build/pos_app
make run    # Build (if needed) and run the application
make clean  # Remove build artifacts
```

### Compiling Directly with g++

Alternatively, compile the application manually:

```bash
mkdir -p build

g++ -std=c++17 -Wall -Wextra -Iinclude \
    src/main.cpp \
    src/Product.cpp \
    src/Inventory.cpp \
    src/Transaction.cpp \
    src/Receipt.cpp \
    src/SalesManager.cpp \
    -o build/pos_app
```

Run the application:

```bash
./build/pos_app
```

All monetary values are displayed in Ethiopian Birr (ETB).
