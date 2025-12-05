#include <iostream>
#include <zmq.hpp>
#include <sqlite3.h>
#include <chrono>
#include <vector>
#include <string>
#include <cmath>

std::string now() {
    auto t = std::chrono::system_clock::now();
    auto tt = std::chrono::system_clock::to_time_t(t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&tt));
    return buf;
}

int main() {
    std::cout << "Processor starting...\n";

    // ---- ZMQ SUBSCRIBER ----
    zmq::context_t ctx;
    zmq::socket_t sub(ctx, zmq::socket_type::sub);
    sub.connect("tcp://127.0.0.1:5556");
    sub.setsockopt(ZMQ_SUBSCRIBE, "", 0);

    // ---- SQLITE DB ----
    sqlite3 *db;
    if (sqlite3_open("marketdata.db", &db) != SQLITE_OK) {
        std::cerr << "DB OPEN ERROR\n";
        return 1;
    }

    const char *create_ticks =
        "CREATE TABLE IF NOT EXISTS ticks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "ts TEXT, symbol TEXT, bid REAL, ask REAL, last REAL, volume INT);";

    const char *create_ind =
        "CREATE TABLE IF NOT EXISTS indicators ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "ts TEXT, symbol TEXT, vwap REAL, volatility REAL, ma_5 REAL, spread REAL);";

    sqlite3_exec(db, create_ticks, nullptr, nullptr, nullptr);
    sqlite3_exec(db, create_ind, nullptr, nullptr, nullptr);

    // rolling storage for MA + volatility
    std::vector<double> prices_ABC, prices_XYZ, prices_OMC;

    // ---- PROCESS LOOP ----
    while (true) {
        zmq::message_t msg;
        sub.recv(msg);

        std::string raw = msg.to_string();
        // Format: SYMBOL {"ts": "...", "bid":..., ...}

        std::string symbol = raw.substr(0, raw.find(" "));
        std::string json = raw.substr(raw.find(" ") + 1);

        double bid, ask, last;
        int volume;

        // VERY SIMPLE JSON PARSE (expected structure)
        sscanf(json.c_str(),
               "{\"ts\":\"%*s\",\"bid\":%lf,\"ask\":%lf,\"last\":%lf,\"volume\":%d}",
               &bid, &ask, &last, &volume);

        double vwap = (bid + ask + last) / 3.0;
        double spread = ask - bid;

        auto &vec = (symbol == "ABC" ? prices_ABC :
                     symbol == "XYZ" ? prices_XYZ :
                     prices_OMC);

        vec.push_back(last);
        if (vec.size() > 20) vec.erase(vec.begin());

        double ma_5 = 0;
        if (vec.size() >= 5) {
            for (int i = vec.size() - 5; i < vec.size(); i++)
                ma_5 += vec[i];
            ma_5 /= 5.0;
        }

        double vol = 0;
        if (vec.size() > 1) {
            double mean = 0;
            for (double p : vec) mean += p;
            mean /= vec.size();
            for (double p : vec) vol += (p - mean) * (p - mean);
            vol = std::sqrt(vol / vec.size());
        }

        // Insert TICK
        std::string sql1 =
            "INSERT INTO ticks (ts,symbol,bid,ask,last,volume) VALUES ('" +
            now() + "','" + symbol + "'," + std::to_string(bid) + "," +
            std::to_string(ask) + "," + std::to_string(last) + "," +
            std::to_string(volume) + ");";

        sqlite3_exec(db, sql1.c_str(), nullptr, nullptr, nullptr);

        // Insert INDICATORS
        std::string sql2 =
            "INSERT INTO indicators (ts,symbol,vwap,volatility,ma_5,spread) VALUES ('" +
            now() + "','" + symbol + "'," + std::to_string(vwap) + "," +
            std::to_string(vol) + "," + std::to_string(ma_5) + "," +
            std::to_string(spread) + ");";

        sqlite3_exec(db, sql2.c_str(), nullptr, nullptr, nullptr);

        std::cout << symbol << " last=" << last << " VWAP=" << vwap << "\n";
    }

    sqlite3_close(db);
    return 0;
}

