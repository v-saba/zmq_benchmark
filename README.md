# ZeroMQ Ping Benchmark

A simple benchmark to measure ZeroMQ's ping time on a local machine using C++.

## Prerequisites

- CMake (>= 3.10)
- ZeroMQ library (libzmq)
- pkg-config
- C++11 compatible compiler

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running the Benchmark

1. Start the ping server in one terminal:
```bash
./ping_server
```

2. In another terminal, run the ping client:
```bash
./ping_client
```

The client will perform 100 ping tests and display statistics including:
- Minimum ping time
- Maximum ping time
- Average ping time
- Median ping time
- 90th percentile
- 95th percentile

All times are reported in microseconds (μs).

