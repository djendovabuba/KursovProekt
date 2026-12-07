# Restaurant Management System

## Overview

A console-based restaurant management system developed in C++ that provides functionality for menu management, inventory control, order processing, and revenue reporting.

The application provides separate interfaces for waiters and managers. All essential data is stored in text files, ensuring persistence between application sessions.

## Features

### Menu Management
- Display available dishes, prices, and required ingredients.
- Add new menu items with ingredient quantities.
- Remove existing menu items.
- Validate input data.

### Order Management
- Place and cancel orders.
- Check ingredient availability before processing an order.
- Automatically deduct ingredients from inventory when an order is placed.
- Restore ingredient quantities when an order is cancelled.
- Display order history.
- Sort orders alphabetically using Bubble Sort.

### Inventory Management
- Display available products and quantities.
- Add new products to the warehouse.
- Increase or decrease existing product quantities.
- Check stock availability.

### Revenue Reporting
- Calculate total revenue.
- Generate daily reports.
- Calculate revenue from a specified date.

### Date Management
- Validate dates in DD.MM.YYYY format.
- Handle leap years and different month lengths.
- Automatically advance the application date.

### Data Persistence
- Load and save restaurant data using text files.
- Preserve menu items, inventory, order history, and the current application date between sessions.

## User Roles

| Functionality | Waiter | Manager |
|---|---|---|
| View menu | Yes | Yes |
| Place and cancel orders | Yes | Yes |
| View and sort order history | Yes | Yes |
| View total revenue | Yes | Yes |
| Manage menu items | No | Yes |
| Manage inventory | No | Yes |
| Generate daily reports | No | Yes |
| View revenue by date | No | Yes |

## Technologies and Programming Concepts

- C++
- Procedural programming
- Structures (`struct`)
- Multidimensional arrays
- Pointers and C-style strings
- Custom string manipulation functions
- File input/output (`fstream`)
- Input validation
- Linear search
- Bubble Sort

## Data Files

| File | Description |
|---|---|
| `menu.txt` | Menu items, prices, and required ingredients |
| `warehouse.txt` | Available products and their quantities |
| `orders.txt` | Order history and order dates |
| `current_date.txt` | Current application date |

## Getting Started

### Using Visual Studio

1. Clone or download the repository.
2. Open the `.sln` solution file in Visual Studio.
3. Build the project.
4. Run the application.

### Using a C++ Compiler

Navigate to the directory containing the source code and compile the application:

```bash
g++ -std=c++17 KursovProekt.cpp -o restaurant
```

Run the application on macOS or Linux:

```bash
./restaurant
```

On Windows:

```powershell
.\restaurant.exe
```

Make sure all required text files are located in the application's working directory.

## Academic Context

This project was developed as part of the Introduction to Programming course during the first year of the Software Engineering bachelor's degree.

- **University:** Sofia University "St. Kliment Ohridski"
- **Faculty:** Faculty of Mathematics and Informatics (FMI)
- **Course:** Introduction to Programming
- **Academic Year:** 2024/2025

## Author

Blagovesta Dzhendova
