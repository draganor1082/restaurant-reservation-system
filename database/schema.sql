PRAGMA foreign_keys = ON;

-- customers table
CREATE TABLE IF NOT EXISTS customers (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	name TEXT NOT NULL,
	phone TEXT NOT NULL,
	is_vip INTEGER NOT NULL DEFAULT 0 CHECK (is_vip IN (0,1))
);

-- tables (Regular and VIP) table
CREATE TABLE IF NOT EXISTS tables (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	capacity INTEGER NOT NULL CHECK (capacity > 0),
	is_active INTEGER NOT NULL DEFAULT 1 CHECK (is_active IN (0,1)),
	is_vip INTEGER NOT NULL DEFAULT 0 CHECK (is_vip IN (0,1)),
	vip_fee REAL NOT NULL DEFAULT 0.0 CHECK (vip_fee >= 0)
);

-- reservations table
CREATE TABLE IF NOT EXISTS reservations (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	customer_id INTEGER NOT NULL,
	table_id INTEGER NOT NULL,
	guest_count INTEGER NOT NULL CHECK (guest_count > 0),
	date TEXT NOT NULL, 
	start_min INTEGER NOT NULL CHECK (start_min >= 0 AND start_min < 1440),
	end_min INTEGER NOT NULL CHECK (end_min > start_min AND end_min < 1440),
	status TEXT NOT NULL DEFAULT 'Confirmed' CHECK (status IN ('Confirmed', 'Cancelled', 'Completed')),

	FOREIGN KEY (customer_id) REFERENCES customers(id) ON DELETE CASCADE,
	FOREIGN KEY (table_id) REFERENCES tables(id) ON DELETE CASCADE
);

CREATE INDEX IF NOT EXISTS idx_reservations_table_date
	ON reservations(table_id, date);