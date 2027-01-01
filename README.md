# 🍔 Food Delivery Management System

A full-stack Food Delivery Management System built using **C++17, SQLite, and Streamlit**. The project simulates food ordering, order management, priority-based dispatch, and delivery partner allocation using fundamental Data Structures and Algorithms.

## 🌐 Live Demo

[Open Food Delivery Management System](https://food-delivery-system-tixvwvec95yd6mwfpygvty.streamlit.app/)


## 📌 Problem Statement

Managing food delivery operations involves handling customer orders, assigning delivery partners efficiently, prioritizing urgent orders, and tracking deliveries.

This project provides a simulated food delivery platform that automates these operations using database management and efficient algorithms.

## ✨ Features

- Interactive web interface built using Streamlit.
- Customer and restaurant menu management.
- Food ordering with quantity and priority selection.
- Priority-based order dispatch.
- Nearest available delivery partner allocation.
- Delivery status tracking.
- Top restaurants ranked by revenue.
- SQLite database with transaction handling.

## 🧠 Data Structures and Algorithms

### 1. Priority Queue
Used to prioritize urgent orders during dispatch. Orders with higher priority are processed first.

### 2. Dijkstra's Algorithm
Used to calculate shortest distances in the simulated road network and identify the nearest available delivery partner.

### 3. Graph
The road network is represented as a graph with locations as vertices and roads as weighted edges.

### 4. Database Transactions
SQLite transactions maintain consistency during order placement, dispatch, and delivery operations.

## 🛠️ Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Backend logic |
| SQLite | Database management |
| SQL | Queries and reporting |
| Streamlit | Web application interface |
| Python | Frontend integration |
| Git & GitHub | Version control |
| Streamlit Community Cloud | Deployment |

## 🗄️ Database

The project uses SQLite with tables for:

- Customers
- Restaurants
- Menu Items
- Delivery Partners
- Orders
- Order Items
- Roads

The database includes foreign keys, constraints, indexes, and transactions.

## 📂 Project Structure

```text
food-delivery-system/
│
├── main.cpp
├── app.py
├── schema.sql
├── requirements.txt
├── packages.txt
├── README.md
└── .gitignore
```

## ⚙️ Run Locally

### Prerequisites
- C++ compiler (g++)
- SQLite development libraries
- Python
- pip

### 1. Clone the repository

```bash
git clone https://github.com/ziyasoni9-cloud/food-delivery-system.git
cd food-delivery-system
```

### 2. Install system dependencies

```bash
sudo apt install g++ libsqlite3-dev
```

### 3. Compile the C++ backend

```bash
g++ -std=c++17 main.cpp -lsqlite3 -o food
```

### 4. Set up Python environment

```bash
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

### 5. Run the web application

```bash
streamlit run app.py
```

## 📊 Project Limitations

- Uses simulated customers, restaurants, delivery partners, and road network data.
- Uses a simulated road-distance graph rather than real-time maps.
- Supports one menu item per order.
- Does not include a machine learning component.
- Designed as an academic project and prototype, not a production-scale delivery platform.

## 👩‍💻 Author

**Ziya Soni**

GitHub: https://github.com/ziyasoni9-cloud

---

*Built to demonstrate the practical application of Data Structures, Algorithms, Database Management, and full-stack integration.*
