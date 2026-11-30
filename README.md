# CS214 Project - Store Inventory System

A console program in C++ that manages the items of a small store.
Made by **Ziad** and **Anas**.

## What the program does
- View all items
- Add an item (ID, name, price, quantity)
- Sell an item (checks the stock first)
- Request a restock (the item ID goes into a queue)
- Process the restock orders (+10 to every ordered item)
- View the sales log (newest sale first)
- Save the items to a file when you exit

## Data structures
| Data structure | Where we use it | Why |
|---|---|---|
| **Hash Table** (separate chaining, our own implementation) | `StoreHash` - stores the items by ID | find and add in O(1) on average |
| **Linked List** | `SalesList` - the sales log | adding a sale at the head in O(1) |
| **Queue** (linked list) | `OrderQueue` - restock orders | orders are processed first in, first out |

## Files
- `inventory.csv` - the items. Format: `id,name,price,qty`. It is read at the start and written when you exit. If it does not exist, 3 default items are created.

## How to run
```
g++ main.cpp -o main
./main
```

## Notes
- No global variables: the objects are created in `main` and the store is passed to functions by reference.
