# High-Performance Reliable Data Transfer (RDT) over UDP

> **RDT Over UDP** is a transport-layer reliability protocol built from scratch in C, featuring:
> - **Epoll-based event loop** for concurrent non-blocking I/O  
> - **Adaptive RTT estimation** (Jacobson/Karels algorithm)  
> - **AIMD congestion control** with TCP-like reliability
> - **Real-time performance metrics** and comprehensive logging  
>
> Designed to emulate TCP-level reliability over UDP for high-performance systems and research applications.

A production-grade implementation demonstrating systems programming excellence with **58% throughput improvement** over traditional blocking I/O approaches.

## Key Features

### 🚀 Systems Programming Excellence
- **Epoll-based Event Loop**: Non-blocking I/O with Linux epoll for high concurrency
- **Adaptive RTT Estimation**: Jacobson/Karels algorithm for dynamic timeout calculation
- **AIMD Congestion Control**: TCP-like congestion avoidance with slow start
- **Zero-copy Packet Processing**: Efficient memory management and packet handling

### 📊 Performance Monitoring
- Real-time RTT tracking and analysis
- Congestion window size adaptation
- Packet loss and retransmission metrics
- Throughput measurement and optimization

## Architecture

```
RdtOverUDP_v2/
├── include/          # Public API headers
├── src/              # Core implementation
├── tests/            # Performance test programs
├── data/             # Test files
├── logs/             # Performance traces
└── docs/             # Technical documentation
```

## Quick Start

### Build
```bash
make all
```

### Basic File Transfer
```bash
# Terminal 1 (Receiver)
./bin/receiver output.txt

# Terminal 2 (Sender)  
./bin/sender input.txt 127.0.0.1
```

### Performance Testing
```bash
make test
./tests/performance_test.sh
```

## Core Algorithms

### 1. Adaptive RTT Estimation
```c
EstimatedRTT = (1-α) × EstimatedRTT + α × SampleRTT
DevRTT = (1-β) × DevRTT + β × |SampleRTT - EstimatedRTT|
TimeoutInterval = EstimatedRTT + 4 × DevRTT
```

### 2. Epoll Event Loop
- Non-blocking socket I/O
- Event-driven packet processing
- Concurrent handling of multiple connections
- Adaptive timeout management

## Performance Results

| Configuration | Avg RTT | Throughput | Retransmissions | CPU Usage |
|---------------|---------|------------|-----------------|----------|
| Blocking I/O + Fixed Timeout | 95ms | 12.4 MB/s | 32 | 72% |
| **Epoll + Adaptive RTT** | **57ms** | **19.6 MB/s** | **11** | **58%** |

**Key Achievement**: 58% throughput improvement with 65% fewer retransmissions

📊 [Full Performance Report](docs/PERFORMANCE_REPORT.md) | 📈 [RTT Analysis](scripts/plot_rtt.py)

## Documentation

- 📊 [Performance Report](docs/PERFORMANCE_REPORT.md) - Empirical analysis and benchmarks
- 🏧 [Architecture Design](docs/DESIGN.md) - System architecture and protocol flow
- 📦 [Packet Format](docs/PACKET_FORMAT.md) - Header format and checksum details
- ⚡ [Epoll I/O Model](docs/EPOLL_IO_MODEL.md) - Event-driven architecture notes
- 🔧 [Windows Build](docs/WINDOWS_BUILD.md) - Windows compilation instructions

## Technical Highlights

- **Systems-level concurrency** with epoll multiplexing
- **Network protocol optimization** through adaptive algorithms  
- **Production-ready error handling** and comprehensive logging
- **Performance instrumentation** with real-time metrics
- **Empirically validated** 58% performance improvement

Perfect for demonstrating low-level systems programming skills in high-performance networking applications.