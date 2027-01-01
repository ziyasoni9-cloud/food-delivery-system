PRAGMA foreign_keys=ON;
CREATE TABLE customers(id INTEGER PRIMARY KEY, name TEXT NOT NULL, location INTEGER NOT NULL);
CREATE TABLE restaurants(id INTEGER PRIMARY KEY, name TEXT NOT NULL, location INTEGER NOT NULL);
CREATE TABLE menu_items(id INTEGER PRIMARY KEY, restaurant_id INTEGER NOT NULL REFERENCES restaurants(id), name TEXT NOT NULL, price INTEGER NOT NULL CHECK(price>0));
CREATE TABLE partners(id INTEGER PRIMARY KEY, name TEXT NOT NULL, location INTEGER NOT NULL, is_free INTEGER NOT NULL DEFAULT 1);
CREATE TABLE orders(id INTEGER PRIMARY KEY, customer_id INTEGER NOT NULL REFERENCES customers(id), partner_id INTEGER REFERENCES partners(id), status TEXT NOT NULL DEFAULT 'PLACED', priority INTEGER NOT NULL DEFAULT 0);
CREATE TABLE order_items(order_id INTEGER NOT NULL REFERENCES orders(id), item_id INTEGER NOT NULL REFERENCES menu_items(id), qty INTEGER NOT NULL CHECK(qty>0), PRIMARY KEY(order_id,item_id));
CREATE TABLE roads(a INTEGER, b INTEGER, km INTEGER);
CREATE INDEX idx_orders_status ON orders(status);
CREATE INDEX idx_menu_rest ON menu_items(restaurant_id);

-- simulated data: 25 locations on a 5x5 grid
WITH RECURSIVE n(i) AS (SELECT 0 UNION ALL SELECT i+1 FROM n WHERE i<24)
INSERT INTO roads SELECT i,i+1,1+i%3 FROM n WHERE i%5<4 UNION ALL SELECT i,i+5,1+i%4 FROM n WHERE i<20;
WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i+1 FROM n WHERE i<50)
INSERT INTO customers SELECT i,'Customer '||i,(i*7)%25 FROM n;
WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i+1 FROM n WHERE i<10)
INSERT INTO restaurants SELECT i,'Restaurant '||i,(i*11)%25 FROM n;
INSERT INTO menu_items(restaurant_id,name,price) SELECT r.id,m.column1,m.column2+r.id*5 FROM restaurants r, (VALUES('Thali',120),('Biryani',160),('Paneer Roll',80)) m;
WITH RECURSIVE n(i) AS (SELECT 1 UNION ALL SELECT i+1 FROM n WHERE i<5)
INSERT INTO partners(id,name,location) SELECT i,'Partner '||i,(i*6)%25 FROM n;
