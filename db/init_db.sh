#!/usr/bin/env bash
DB_FILE="./data/market.db"
mkdir -p "$(dirname "$DB_FILE")"
sqlite3 "$DB_FILE" < schema.sql
echo "DB created at $DB_FILE"
