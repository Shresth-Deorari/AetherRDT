# RDT Protocol Design

## Architecture Overview

The RDT implementation uses a layered architecture optimized for performance and reliability:

```
┌─────────────────────────────────────┐
│           Application Layer         │
├─────────────────────────────────────┤
│         RDT Protocol Layer          │
│  ┌─────────────┐ ┌─────────────────┐ │
│  │ Congestion  │ │   Event Loop    │ │
│  │ Control     │ │   (epoll)       │ │
│  └─────────────┘ └─────────────────┘ │
├─────────────────────────────────────┤
│         Socket Layer (UDP)          │
└─────────────────────────────────────┘
```

## Key Components

### 1. Event-Driven I/O (epoll)
- **Non-blocking sockets**: All I/O operations are non-blocking
- **Event multiplexing**: Single thread handles multiple connections
- **Adaptive timeouts**: Dynamic timeout based on RTT estimation

### 2. Go-Back-N with Enhancements
- **Sliding window**: Configurable window size based on congestion control
- **Selective acknowledgment**: Efficient ACK processing
- **Fast retransmit**: 3 duplicate ACKs trigger immediate retransmission

### 3. Congestion Control
- **Slow start**: Exponential window growth
- **Congestion avoidance**: Linear growth after threshold
- **Fast recovery**: Multiplicative decrease on loss

## Performance Optimizations

### RTT Estimation
- Jacobson/Karels algorithm for smooth RTT tracking
- Deviation calculation for timeout variance
- Minimum timeout bounds to prevent thrashing

### Memory Management
- Pre-allocated packet buffers
- Zero-copy data paths where possible
- Efficient checksum calculation

### Concurrency
- Event-driven architecture eliminates blocking
- Single-threaded design avoids synchronization overhead
- Batched packet processing for efficiency