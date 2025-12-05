PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS ticks (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  ts TEXT NOT NULL,
  symbol TEXT NOT NULL,
  bid REAL,
  ask REAL,
  last REAL,
  volume INTEGER
);

CREATE TABLE IF NOT EXISTS indicators (
  id INTEGER PRIMARY KEY AUTOINCREMENT,
  ts TEXT NOT NULL,
  symbol TEXT NOT NULL,
  vwap REAL,
  volatility REAL,
  ma_10 REAL,
  ma_50 REAL,
  spread REAL,
  volume_agg INTEGER
);

CREATE INDEX IF NOT EXISTS idx_ticks_symbol_ts ON ticks(symbol, ts);
CREATE INDEX IF NOT EXISTS idx_indicators_symbol_ts ON indicators(symbol, ts);
