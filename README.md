# Food Delivery Order System (C++17, SQLite)

## Run (Ubuntu / WSL)
    sudo apt install g++ libsqlite3-dev
    g++ -std=c++17 main.cpp -lsqlite3 -o food
    ./food

## Features
- Tables for customers, restaurants, menu items, partners, orders, order items and roads
- Foreign keys, checks, indexes and transactions
- Priority queue for dispatch order; Dijkstra to find the nearest free partner
- Top restaurants report

## Limits
Data is simulated. One menu item per order. Prices are read from the current menu.
No machine learning component.

## Try it
2 -> `1 1 2 0`, then 2 -> `2 5 1 1`, then 3, 4 -> `2`, and 6.
