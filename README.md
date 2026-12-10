# Atlas - Market Data Handler

[![CI](https://github.com/Mhmiah8/Atlas-market-data-handler/actions/workflows/ci.yml/badge.svg)](https://github.com/Mhmiah8/Atlas-market-data-handler/actions/workflows/ci.yml)

A low-latency market data ingestion and order book management system designed for quantitative research workflows. Atlas processes raw tick data, maintains a coherent real-time order book, and surfaces derived analytics such as VWAP, rolling averages, and spread for downstream strategy development.

## Why Atlas Exists

Quantitative researchers need fast, reliable access to market microstructure data. Off-the-shelf solutions are often too slow for high-volume processing, too expensive for exploratory workflows, or too inflexible for custom research. Atlas fills that gap with a lightweight C++ core that prioritises speed and simplicity: ingest raw ticks, maintain order book state, and output actionable metrics.

## Features

- Sub-microsecond trade processing: 1M trades in under 0.1 s (9M+ trades/sec) in a Linux Release build
- Real-time order book maintenance with crossed-market protection
- Volume-weighted average price (VWAP) over the latest 100 trades
- Rolling average price over a configurable window
- Best bid, best ask, and spread tracking
- Malformed row rejection with bounded diagnostics
- Streaming CSV ingestion with no dataset-size limit
- Built-in performance metrics for latency, throughput, and trade count
- Standard-library-only C++ core with no external runtime dependencies

## Architecture

```text
+------------------+     +-------------------+     +------------------+     +----------------+
| CSV / Tick       | --> | Ingestion Engine  | --> | Order Book       | --> | Metrics Output |
| Source           |     | Parse + Validate  |     | Quotes + VWAP    |     | Stats + Summary |
+------------------+     +-------------------+     +------------------+     +----------------+
```

## Data Format

Atlas accepts one trade per CSV row:

```csv
timestamp_ms,price,quantity,is_buy
1700000000000,64123.5,0.15,1
1700000000100,64124.0,0.05,0
```

- `timestamp_ms`: milliseconds since epoch, represented as a `long long`
- `price`: decimal trade price, represented as a `double`
- `quantity`: trade quantity, represented as a `double`
- `is_buy`: `1` for a buy trade and `0` for a sell trade

The header row is optional when using the parser, and malformed rows are skipped with diagnostics.

## Build

CMake 3.20 or newer and a C++20 compiler are required.

### Configure

```powershell
cmake -S . -B build
```

### Debug build

```powershell
cmake --build build --config Debug
```

### Release build

```powershell
cmake --build build --config Release
```

On Linux and macOS, configure a Release build in one step instead:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

On single-configuration generators, the executable is typically available at `build/atlas`. Visual Studio multi-configuration builds place it under `build/Debug/atlas.exe` or `build/Release/atlas.exe` on Windows.

## Usage

Generate a one-million-row sample dataset with the standard-library Python generator:

```powershell
python generate_sample_data.py
```

If the Windows Python launcher is installed, this is equivalent:

```powershell
py generate_sample_data.py
```

Run Atlas against the generated data:

```powershell
.\build\Release\atlas.exe sample_trades.csv
```

On Linux or macOS:

```bash
./build/atlas sample_trades.csv
```

Both Windows (CRLF) and Unix (LF) line endings are accepted.

The executable reports progress every 100,000 valid trades and prints a final summary containing the order book state, rolling average, VWAP, and processing metrics.

## Performance

Release build, 1M trades from `sample_trades.csv`:

| Environment | Processing time | Throughput | Per trade |
|---|---|---|---|
| Ubuntu 24.04, g++ 13.3, 4 vCPU Intel Xeon @ 2.30GHz (Dec 2026, 5 runs) | 75–78 ms | ~13 million trades/sec | ~0.08 µs |
| Windows, Visual Studio Release (original run, output below) | 1.67 s | 598,353 trades/sec | 1.67 µs |

Timings cover parsing and order book updates for the whole file, including the progress output every 100,000 rows. Processing is single-threaded. Results depend on compiler, build configuration, storage, operating system, and hardware.

### Release output

```text
Processed 1000000 rows

Summary
Trades processed: 1000000
Best bid: 50003.2
Best ask: 50003.2
Spread: 0
Last price: 55556
Rolling average (last 10): 55559.3
VWAP (last 100): 55557.7

Metrics
Total trades processed: 1000000
Total processing time: 1671.252 ms
Average time per trade: 1.671 us
Trades per second: 598353.702
```


## Design Decisions

- **C++20:** Keeps the performance-critical path close to the hardware while providing modern language facilities.
- **`std::string_view` and `std::from_chars`:** Avoid per-field string allocations and exception-based numeric parsing.
- **`std::deque`:** Provides O(1) insertion and removal at both ends for bounded trade history.
- **Streaming processing:** Reads and processes one row at a time without loading the full dataset into memory.
- **Crossed-market protection:** Rejects quote updates that would create an invalid bid/ask relationship.
- **Bounded diagnostics:** Reports crossing warnings without allowing console output to dominate ingestion time.

## Technologies

- C++20
- Standard Template Library (STL)
- CMake
- Python standard library for synthetic data generation

## Limitations & Roadmap

- Currently single-threaded; multi-threaded ingestion is planned.
- The order book is quote-level only; full depth-of-book support is planned.
- Binary exchange protocols such as ITCH and OUCH are planned.
- The current input path is CSV-oriented; direct feed adapters are planned.
