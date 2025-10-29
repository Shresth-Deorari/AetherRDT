# Packet Format Specification

## RDT Packet Header (12 bytes)

```
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|           Checksum            |            Length             |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                        Sequence Number                        |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                         Timestamp                             |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                               |
|                        Data Payload                           |
|                        (up to 500 bytes)                     |
|                                                               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

## Field Descriptions

- **Checksum (16 bits)**: Internet checksum for error detection
- **Length (16 bits)**: Data payload length in bytes
- **Sequence Number (32 bits)**: Packet sequence number for ordering
- **Timestamp (32 bits)**: Sender timestamp in milliseconds for RTT calculation

## ACK Packet Format

ACK packets use the same header format with:
- Length = 0 (no data payload)
- Sequence Number = ACK number
- Timestamp = ACK generation time

## Checksum Calculation

Standard Internet checksum algorithm:
1. Set checksum field to 0
2. Compute 16-bit one's complement sum of header + data
3. Take one's complement of result