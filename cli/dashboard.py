import sqlite3
import time
import curses

# IMPORTANT: Processor writes DB inside processor/build
DB_PATH = "processor/build/marketdata.db"


def fetch_data():
    try:
        conn = sqlite3.connect(DB_PATH)
        cur = conn.cursor()

        cur.execute("""
            SELECT symbol, vwap, volatility, ma_5, spread, ts 
            FROM indicators 
            ORDER BY ts DESC 
            LIMIT 15;
        """)

        rows = cur.fetchall()
        conn.close()
        return rows

    except Exception as e:
        return [("ERROR", str(e), "", "", "", "")]


def draw_dashboard(stdscr):
    curses.curs_set(0)
    stdscr.nodelay(True)

    while True:
        stdscr.clear()
        stdscr.addstr(0, 2, "=== REAL-TIME MARKET DASHBOARD ===", curses.A_BOLD)
        stdscr.addstr(2, 0, "Symbol | VWAP | Volatility | MA(5) | Spread | Timestamp")
        stdscr.addstr(3, 0, "-" * 70)

        data = fetch_data()

        row_y = 5
        for row in data:
            line = f"{row[0]:<6} | {row[1]:<8} | {row[2]:<10} | {row[3]:<6} | {row[4]:<6} | {row[5]}"
            stdscr.addstr(row_y, 0, line)
            row_y += 1

        stdscr.refresh()
        time.sleep(0.5)


def main():
    curses.wrapper(draw_dashboard)


if __name__ == "__main__":
    main()

