# ECommerce Project

A simple console-based e-commerce system written in C++. This project demonstrates a small shopping platform with customer and admin workflows, product catalog management, shopping cart functionality, orders, reviews, and coupons.

## Features

- Customer account management
- Admin product management
- Product catalog with categories, descriptions, pricing, stock, and tags
- Shopping cart add/update/remove support
- Order creation and history tracking
- Coupon discount support
- Product reviews and ratings
- Serialized storage-friendly class structure
- Console UI entry point via `main.cpp`

## Project Structure

- `main.cpp` - application entry point
- `include/ecommerce.hpp` - core class declarations and helper function prototypes

## Classes

- `ECommerceSystem` - main system controller that initializes data and runs the application
- `Product` - product details, pricing, stock, rating, and serialization
- `User` - base user class with authentication and activation state
- `Customer` - customer-specific data, shopping cart, order history, wishlist, and spending
- `Admin` - administrative user capabilities and inventory management
- `ShoppingCart` / `CartItem` - cart item storage, quantity management, and totals
- `Order` - order details, status, delivery tracking, and final total calculation
- `Review` - product review metadata and display support
- `Coupon` - discount code, expiry, minimum amount, and discount calculation

## Build Instructions

From the project root, compile with a C++ compiler such as `g++`:

```bash
g++ -std=c++17 main.cpp -o ecommerce
```

Then run:

```bash
./ecommerce
```

On Windows PowerShell:

```powershell
.
\ecommerce.exe
```

## Notes

- The current implementation is console-based and uses `include/ecommerce.hpp` for most of the application logic.
- You can extend the system by adding persistence, improved input handling, a richer UI, or new e-commerce features like payment gateways, inventory reports, or product search.

## License

This repository is provided as-is for learning and experimentation.
