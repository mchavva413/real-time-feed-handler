# Real-Time Market Feed Handler  
**C++ Ultra-Low-Latency Processor | Python Tick Simulator | SQLite Storage | Live CLI Dashboard**

This project demonstrates a **complete real-time market data pipeline**, similar to what low-latency trading firms build.  
It includes:

- **Python Tick Simulator** → streams real-time market ticks using ZeroMQ  
- **C++ Feed Processor** → computes VWAP, volatility, moving averages, spreads  
- **SQLite Storage** → persists computed indicators  
- **Python CLI Dashboard** → real-time terminal-based market monitor  

This end-to-end system simulates how professional trading systems handle, process, and visualize fast market data.

## ✨ Features

### **📡 Real-Time Tick Simulator (Python)**
- Sends synthetic ticks for symbols: `ABC`, `XYZ`, `OMC`
- Publishes ticks at ~20 updates/second
- Uses ZeroMQ PUSH socket
- Injects random spreads, prices, and volume

### **⚡ Ultra-Low Latency C++ Processor**
- Subscribes to ZeroMQ tick stream
- Computes:
  - **VWAP**
  - **Volatility**
  - **5-period Moving Average (MA5)**
  - **Bid/Ask Spread**
- Stores results in SQLite (`marketdata.db`)

### **📊 Real-Time CLI Dashboard (Python)**
- Reads indicators from SQLite
- Displays:
  - Symbol  
  - VWAP  
  - Volatility  
  - MA(5)  
  - Spread  
  - Timestamp  
- Auto-refreshing terminal view  
- Built using rich ASCII formatting for clean terminal UI

### 🧠 Learnings & Technical Highlights

Implemented ZeroMQ for high-speed PUB/SUB communication

Wrote a C++ indicator engine similar to real quant systems

Built structured SQLite schemas for time-series storage

Designed a real-time TUI dashboard for monitoring streams

Demonstrated multi-language integration (C++ + Python)

### 📜 License

MIT License — free to use, customize, and share.
