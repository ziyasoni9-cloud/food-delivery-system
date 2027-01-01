import streamlit as st
import pandas as pd
import sqlite3
import subprocess
import os

st.set_page_config(
    page_title="Food Delivery System",
    page_icon="🍔",
    layout="wide"
)

st.title("🍔 Food Delivery Management System")
st.caption("C++17 | SQLite | Dijkstra's Algorithm | Priority Queue")

# Compile C++ backend
if not os.path.exists("food"):
    result = subprocess.run(
        ["g++", "-std=c++17", "main.cpp", "-lsqlite3", "-o", "food"],
        capture_output=True, text=True
    )
    if result.returncode != 0:
        st.error(result.stderr)
        st.stop()

# Initialize database if it does not exist
if not os.path.exists("food.db"):
    subprocess.run(["./food"], input="0\n", text=True, capture_output=True)

def run_cpp(inputs):
    result = subprocess.run(
        ["./food"],
        input=inputs,
        capture_output=True,
        text=True
    )
    return result.stdout + result.stderr

def get_data(sql):
    conn = sqlite3.connect("food.db")
    data = conn.execute(sql).fetchall()
    conn.close()
    return data

st.sidebar.title("Navigation")
page = st.sidebar.radio(
    "Select operation",
    ["Dashboard", "Menu", "Place Order", "Dispatch", "Deliver", "Orders", "Top Restaurants"]
)

if page == "Dashboard":
    st.subheader("Dashboard")

    orders = get_data("SELECT COUNT(*) FROM orders")[0][0]
    delivered = get_data("SELECT COUNT(*) FROM orders WHERE status='DELIVERED'")[0][0]
    pending = get_data("SELECT COUNT(*) FROM orders WHERE status='PLACED'")[0][0]

    c1, c2, c3 = st.columns(3)
    c1.metric("Total Orders", orders)
    c2.metric("Delivered Orders", delivered)
    c3.metric("Pending Orders", pending)

    st.info("Welcome to the Food Delivery Management System!")

elif page == "Menu":
    st.subheader("Restaurant Menu")
    data = get_data("""
        SELECT m.id, r.name, m.name, m.price
        FROM menu_items m
        JOIN restaurants r ON r.id=m.restaurant_id
    """)
    df = pd.DataFrame(
        data,
        columns=["Item ID", "Restaurant Name", "Food Item", "Price (₹)"]
    )
    st.dataframe(df, width="stretch")

elif page == "Place Order":
    st.subheader("Place a New Order")

    customers = get_data("SELECT id, name FROM customers")
    items = get_data("""
        SELECT m.id, r.name, m.name, m.price
        FROM menu_items m
        JOIN restaurants r ON r.id=m.restaurant_id
    """)

    with st.form("order_form"):
        customer = st.selectbox(
            "Select Customer",
            customers,
            format_func=lambda x: f"{x[1]} (ID: {x[0]})"
        )

        item = st.selectbox(
            "Select Food Item",
            items,
            format_func=lambda x: f"{x[2]} - {x[1]} - ₹{x[3]}"
        )

        quantity = st.number_input("Quantity", min_value=1, value=1)
        priority = st.checkbox("Urgent Order")

        submit = st.form_submit_button("Place Order")

    if submit:
        output = run_cpp(
            f"2\n{customer[0]} {item[0]} {quantity} {int(priority)}\n0\n"
        )
        st.code(output)
        

elif page == "Dispatch":
    st.subheader("Dispatch Orders")

    if st.button("Dispatch Pending Orders"):
        output = run_cpp("3\n0\n")
        st.code(output) 
        

elif page == "Deliver":
    st.subheader("Mark Order as Delivered")

    orders = get_data(
        "SELECT id FROM orders WHERE status='ASSIGNED'"
    )

    if orders:
        order_id = st.selectbox("Select Order", [x[0] for x in orders])

        if st.button("Confirm Delivery"):
            output = run_cpp(f"4\n{order_id}\n0\n")
            st.code(output)
            st.rerun()
    else:
        st.info("No orders are currently assigned.")

elif page == "Orders":
    st.subheader("All Orders")

    data = get_data("""
        SELECT id, customer_id, partner_id, status, priority
        FROM orders ORDER BY id DESC
    """)

    df = pd.DataFrame(
        data,
        columns=["Order ID", "Customer ID", "Partner ID", "Status", "Priority"]
    )
    st.dataframe(df, width="stretch")
elif page == "Top Restaurants":
    st.subheader("Top 5 Restaurants by Revenue")

    data = get_data("""
        SELECT r.name,
        COUNT(DISTINCT oi.order_id) AS orders,
        SUM(oi.qty*m.price) AS revenue
        FROM order_items oi
        JOIN menu_items m ON m.id=oi.item_id
        JOIN restaurants r ON r.id=m.restaurant_id
        GROUP BY r.id
        ORDER BY revenue DESC
        LIMIT 5
    """)
    df = pd.DataFrame(
        data,
        columns=["Restaurant Name", "Total Orders", "Total Revenue (₹)"]
    )

    st.dataframe(df, width="stretch")
