# ☕ Healthy Café Management System

A console-based café ordering system in C++ that shows object-oriented programming: encapsulation, inheritance, polymorphism and file handling. It was built as an open-ended lab project at AUST (EEE).

<img width="655" alt="Console output of the Healthy Café system showing the menu and a receipt" src="https://github.com/user-attachments/assets/045ae1ce-b286-4563-874d-4941b279243c" />

## Features
- Menu with prices (BDT) and calories
- Automatic 35% student discount, using polymorphism (`StudentCustomer` overrides `discountRate()`)
- Calorie total for every order
- Order history saved to `orders.txt` (new orders are added; old ones are kept)
- Input validation: letters or invalid menu numbers don't crash the program
- Empty orders are cancelled instead of saved

## OOP Concepts Used
| Concept | Where |
|---|---|
| Encapsulation | Private data with getters in `MenuItem` and `Order` |
| Inheritance | `StudentCustomer` derives from `Customer` |
| Polymorphism | `virtual discountRate()` and `type()` |
| Composition | `Order` holds a `Customer` and a list of `MenuItem` objects |
| File I/O | `ofstream` (append mode) and `ifstream` |
| Smart pointers | `unique_ptr<Customer>` |

## Class Structure
```
Cafe ──has──> MenuItem (menu)
  │
  └─creates─> Order ──has──> Customer (base)
                   │             ▲
                   │             └── StudentCustomer (derived)
                   └──has──> MenuItem (items)
```

## How to Run
Requires a C++17 compiler (g++ / MinGW; Code::Blocks works too).

```bash
g++ -std=c++17 -Wall cafe.cpp -o cafe
./cafe          # Windows: cafe.exe
```

## Sample Output
```
---- Receipt ----
Name: Ahnaf
Customer: Student (35% off)
Items:
  - Burger       90.00 BDT
  - Salad        60.00 BDT
Total Calories: 450 kcal
Subtotal: 150.00 BDT
Total Bill: 97.50 BDT
-----------------
```

## What I Learned
- Why `virtual` functions let one `Order` class handle different customer types
- Opening a file with `ios::app` so the history isn't overwritten
- Clearing `cin` after invalid input so the menu doesn't loop forever

## Future Improvements
- Item quantities and removing items from an order
- Daily sales report from the saved orders
- Calorie limit warning for a "healthy" order

## Author
[Mysha Samiha Ava] · B.Sc. EEE, Ahsanullah University of Science and Technology (AUST)
