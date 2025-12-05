#!/usr/bin/env python3
import time, json, random, datetime
import zmq

ctx = zmq.Context()
sock = ctx.socket(zmq.PUB)
sock.bind("tcp://127.0.0.1:5556")

symbols = ["OMC", "ABC", "XYZ"]

def gen_tick(sym):
    base = {"OMC": 100.0, "ABC": 50.0, "XYZ": 200.0}
    mid = base.get(sym, 100.0) + random.uniform(-0.5, 0.5)
    spread = 0.01 + random.random()*0.1
    bid = mid - spread/2
    ask = mid + spread/2
    last = bid + random.random()*(ask-bid)
    volume = random.randint(1, 1000)
    return {
      "ts": datetime.datetime.utcnow().isoformat()+"Z",
      "symbol": sym,
      "bid": round(bid,6),
      "ask": round(ask,6),
      "last": round(last,6),
      "volume": volume
    }

print("Simulator: publishing ticks on tcp://127.0.0.1:5556")
time.sleep(0.5)  # allow subscribers to connect
while True:
    sym = random.choice(symbols)
    tick = gen_tick(sym)
    # publish as "<symbol> <json>"
    sock.send_string(sym + " " + json.dumps(tick))
    time.sleep(0.05)  # ~20 ticks/sec overall
