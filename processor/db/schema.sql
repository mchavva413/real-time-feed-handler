CREATE TABLE IF NOT EXISTS ticks (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    ts TEXT,
    symbol TEXT,
    bid REAL,
    ask REAL,
    last REAL,
    volume INTEGER
);

CREATE TABLE IF NOT EXISTS indicators (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    ts TEXT,
    symbol TEXT,
    vwap REAL,
    volatility REAL,
    ma_5 REAL,
    spread REAL
);


