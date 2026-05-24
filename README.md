# 🛒 E-Commerce Order Management System — C++

A console-based e-commerce backend simulation built in **Modern C++ (C++17)**, demonstrating layered service architecture, **OOP design patterns**, **thread-safe inventory management**, and **smart pointer memory semantics**.

> The codebase mirrors real-world backend architecture decisions — clean service separation, thread-safe stock control, and runtime-swappable payment strategies.

---

## 📐 Architecture Overview

```
OrderService  (main entry point — orchestrates all services)
│
├── ProductCatalog       (search & lookup)
├── CartService          (per-user shopping carts)
├── InventoryService     (thread-safe stock management)
├── Payment              (Strategy Pattern)
│   └── PaymentFactory   (Factory Pattern)
├── Order
│   └── OrderItem[]
└── Publisher            (Observer Pattern — order notifications)
    └── Subscriber[]
```

---

## 🧩 Design Patterns Used

| Pattern | Where Applied | Why |
|---|---|---|
| **Strategy** | `Payment` hierarchy (UPI, CreditCard, DebitCard, Cash) | Swap payment method at runtime without changing `OrderService` logic |
| **Factory** | `PaymentFactory` | Centralizes payment object creation |
| **Observer** | `Publisher` + `Subscriber` | Decouples order status notifications from order processing |

---

## ⚙️ Key C++ Concepts Demonstrated

- **Smart Pointers** — `shared_ptr` for `Product` (shared across catalog, cart, order); `unique_ptr` for owned objects like `Order`, `OrderItem`, `Payment`
- **Move Semantics** — ownership transferred via `std::move` into service containers
- **Thread Safety** — `InventoryService` uses per-product `std::mutex` via `lock_guard` to prevent race conditions on stock
- **Structured Bindings** — `for (auto& [id, p] : products)` used throughout for clean map iteration (C++17)
- **Exception Handling** — payment failures caught in `placeOrder()`; inventory rolled back before returning
- **Polymorphism** — `Payment` and `Notifier` use pure virtual interfaces
- **STL** — `unordered_map`, `vector`, `shared_ptr`, `unique_ptr`

---

## 🗂️ Class Responsibilities

### `OrderService`
Main orchestrator. Coordinates all services to place an order in 11 sequential steps — from cart validation to notification. Holds non-owning raw pointers to all injected services (dependency injection).

### `ProductCatalog`
Stores products in an `unordered_map<int, shared_ptr<Product>>`. Supports lookup by ID and substring search by name.

### `ShoppingCart` + `CartService`
`ShoppingCart` manages `productId → quantity` mappings. `CartService` manages one cart per user (`userId → ShoppingCart`). Supports add, remove, update quantity, and clear.

### `InventoryService`
Tracks `available` and `reserved` stock per product. Uses per-product `mutex` for fine-grained locking. Supports:
- `addstock()` — increase available stock
- `reserve()` — move qty from available → reserved (atomic check-and-lock)
- `commit()` — remove from reserved after successful payment
- `release()` — return reserved qty to available on failure/cancellation

### `Order` + `OrderItem`
`Order` owns its `OrderItem[]` via `unique_ptr`. `OrderItem` holds a `shared_ptr<Product>` and quantity; computes its own line total.

### `Payment` *(Strategy)*
Abstract base with `Pay(int Amount)`. Subclasses: `UPI`, `CreditCard`, `DebitCard`, `Cash`. Locks out after 3 incorrect PIN attempts using exception propagation.

### `Publisher` + `Subscriber` *(Observer)*
`Publisher` maintains a list of `Subscriber` instances and broadcasts order status messages to all of them via `notifyall()`.

---

## 🔄 Order Placement Flow

```
placeOrder()
    │
    ├── 1. Get user cart
    ├── 2. Reserve inventory      (rollback on failure)
    ├── 3. Create Order object
    ├── 4. Build OrderItems from catalog
    ├── 5. Calculate total
    ├── 6. Process payment        (rollback inventory on failure)
    ├── 7. Commit inventory
    ├── 8. Clear cart
    ├── 9. Notify subscribers
    ├── 10. Store order
    └── 11. Return Order*
```

---

## 🔐 Thread-Safe Inventory

Per-product locking ensures concurrent orders don't oversell the same item:

```
Thread A (Order #1)          Thread B (Order #2)
────────────────────────────────────────────────
reserve(productId=101, 1)
  lock(locks[101])
  available: 5 → 4
  reserved:  0 → 1
  unlock(locks[101])
                             reserve(productId=101, 1)
                               lock(locks[101])
                               available: 4 → 3
                               reserved:  1 → 2
                               unlock(locks[101])
```

---

## 🚀 Build & Run

**Requirements:** C++17 compiler, MSVC / GCC / Clang

### Visual Studio (Windows)
1. Create a new **Console Application** project
2. Add all `.h` and `.cpp` files to the project
3. Set standard to **C++17** → Project Properties → C/C++ → Language → C++ Language Standard
4. Build and run (`Ctrl+F5`)

### GCC / Clang (Linux / macOS)
```bash
g++ -std=c++17 -pthread -o ecommerce main.cpp
./ecommerce
```

---

## 💳 Payment PIN (for testing)

All payment methods use PIN `1234` (hardcoded for demo). Three wrong attempts throw a `runtime_error` and cancel the transaction, rolling back reserved inventory automatically.

---

## 📁 Project Structure

```
ecommerce-cpp/
│
├── User.h / User.cpp
├── Product.h / Product.cpp
├── ProductCatalog.h / ProductCatalog.cpp
├── ShoppingCart.h / ShoppingCart.cpp
├── CartService.h / CartService.cpp
├── InventoryService.h / InventoryService.cpp
├── Payment.h / Payment.cpp          # UPI, CreditCard, DebitCard, Cash
├── PaymentFactory.h
├── OrderItem.h / OrderItem.cpp
├── Order.h / Order.cpp
├── Publisher.h / Publisher.cpp      # Observer + Subscriber
├── OrderService.h / OrderService.cpp
└── main.cpp
```

---

## 👤 Author

**Pramod** — C++ Developer