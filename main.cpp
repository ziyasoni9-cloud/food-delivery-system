#include <sqlite3.h>
#include <climits>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

sqlite3* db;
using Rows = vector<vector<string>>;

// Prepared statement with integer parameters
Rows query(const string& sql, const vector<int>& args = {}) {
    sqlite3_stmt* st;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &st, nullptr) != SQLITE_OK)
        throw runtime_error(sqlite3_errmsg(db));
    for (size_t i = 0; i < args.size(); i++) sqlite3_bind_int(st, i + 1, args[i]);
    Rows rows;
    int rc;
    while ((rc = sqlite3_step(st)) == SQLITE_ROW) {
        vector<string> row;
        for (int c = 0; c < sqlite3_column_count(st); c++) {
            auto t = sqlite3_column_text(st, c);
            row.push_back(t ? (const char*)t : "-");
        }
        rows.push_back(row);
    }
    sqlite3_finalize(st);
    if (rc != SQLITE_DONE) throw runtime_error(sqlite3_errmsg(db));
    return rows;
}

void print(const Rows& rows) {
    if (rows.empty()) cout << "No records\n";
    for (auto& r : rows) {
        for (auto& v : r) cout << v << " | ";
        cout << '\n';
    }
}

// Dijkstra: shortest distance from src to every location
vector<int> dijkstra(int src) {
    vector<vector<pair<int,int>>> g(25);
    for (auto& r : query("SELECT a,b,km FROM roads")) {
        int a = stoi(r[0]), b = stoi(r[1]), w = stoi(r[2]);
        g[a].push_back({b, w});
        g[b].push_back({a, w});
    }
    vector<int> dist(25, INT_MAX);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({dist[src] = 0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : g[u])
            if (d + w < dist[v]) pq.push({dist[v] = d + w, v});
    }
    return dist;
}

void placeOrder(int customer, int item, int qty, int priority) {
    query("BEGIN");
    try {
        query("INSERT INTO orders(customer_id,priority) VALUES(?,?)", {customer, priority});
        int id = sqlite3_last_insert_rowid(db);
        query("INSERT INTO order_items VALUES(?,?,?)", {id, item, qty});
        query("COMMIT");
        cout << "Order " << id << " placed\n";
    } catch (...) {
        query("ROLLBACK");
        throw;
    }
}

// Highest priority first, then oldest; nearest free partner gets it
void dispatch() {
    priority_queue<pair<int,int>> waiting; // {priority, -orderId}
    for (auto& r : query("SELECT id,priority FROM orders WHERE status='PLACED'"))
        waiting.push({stoi(r[1]), -stoi(r[0])});
    if (waiting.empty()) cout << "No pending orders\n";

    while (!waiting.empty()) {
        int id = -waiting.top().second;
        waiting.pop();
        auto info = query(
            "SELECT r.location, c.location FROM orders o "
            "JOIN customers c ON c.id=o.customer_id "
            "JOIN order_items oi ON oi.order_id=o.id "
            "JOIN menu_items m ON m.id=oi.item_id "
            "JOIN restaurants r ON r.id=m.restaurant_id WHERE o.id=?", {id});
        int shop = stoi(info[0][0]), home = stoi(info[0][1]);
        auto dist = dijkstra(shop);
        int best = -1, bestDist = INT_MAX;
        for (auto& p : query("SELECT id,location FROM partners WHERE is_free=1")) {
            int d = dist[stoi(p[1])];
            if (d < bestDist) { bestDist = d; best = stoi(p[0]); }
        }
        if (best == -1) { cout << "No free partner, remaining orders wait\n"; break; }
        query("BEGIN");
        query("UPDATE orders SET status='ASSIGNED', partner_id=? WHERE id=?", {best, id});
        query("UPDATE partners SET is_free=0 WHERE id=?", {best});
        query("COMMIT");
        cout << "Order " << id << " -> Partner " << best << " (" << bestDist
             << " km to restaurant, " << dist[home] << " km to customer)\n";
    }
}

void deliver(int id) {
    if (query("SELECT 1 FROM orders WHERE id=? AND status='ASSIGNED'", {id}).empty()) {
        cout << "Order is not out for delivery\n";
        return;
    }
    query("BEGIN");
    query("UPDATE partners SET is_free=1, location=(SELECT c.location FROM orders o JOIN customers c "
          "ON c.id=o.customer_id WHERE o.id=?1) WHERE id=(SELECT partner_id FROM orders WHERE id=?1)", {id});
    query("UPDATE orders SET status='DELIVERED' WHERE id=?", {id});
    query("COMMIT");
    cout << "Delivered\n";
}

int main() {
    bool fresh = !ifstream("food.db").good();
    if (sqlite3_open("food.db", &db) != SQLITE_OK) return 1;
    if (fresh) {
        ifstream f("schema.sql");
        stringstream s;
        s << f.rdbuf();
        if (!f || sqlite3_exec(db, s.str().c_str(), 0, 0, 0) != SQLITE_OK) {
            cerr << "Could not load schema.sql\n";
            sqlite3_close(db);
            remove("food.db");
            return 1;
        }
    }
    query("PRAGMA foreign_keys=ON");
    int ch;
    while (true) {
        cout << "\n1.Menu 2.Place order 3.Dispatch 4.Deliver 5.Orders 6.Top restaurants 0.Exit\n> ";
        if (!(cin >> ch) || ch == 0) break;
        try {
            if (ch == 1)
                print(query("SELECT m.id,r.name,m.name,m.price FROM menu_items m JOIN restaurants r ON r.id=m.restaurant_id"));
            else if (ch == 2) {
                int c, i, q, p;
                cout << "customer_id(1-50) item_id quantity priority(0/1): ";
                if (!(cin >> c >> i >> q >> p)) break;
                placeOrder(c, i, q, p);
            } else if (ch == 3) dispatch();
            else if (ch == 4) {
                int id;
                cout << "order_id: ";
                if (!(cin >> id)) break;
                deliver(id);
            } else if (ch == 5) print(query("SELECT id,customer_id,partner_id,status FROM orders"));
            else if (ch == 6)
                print(query("SELECT r.name, COUNT(DISTINCT oi.order_id) AS orders, SUM(oi.qty*m.price) AS revenue "
                            "FROM order_items oi JOIN menu_items m ON m.id=oi.item_id "
                            "JOIN restaurants r ON r.id=m.restaurant_id GROUP BY r.id ORDER BY revenue DESC LIMIT 5"));
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
    sqlite3_close(db);
}
