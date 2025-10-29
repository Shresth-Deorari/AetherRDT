#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>

#define RDT_HEADER_SIZE 12
#define RDT_DATA_SIZE 500
#define RDT_MAX_PACKET_SIZE (RDT_HEADER_SIZE + RDT_DATA_SIZE)

typedef struct {
    uint16_t checksum;
    uint16_t length;
    uint32_t seq_num;
    uint32_t timestamp;
} __attribute__((packed)) rdt_header_t;

typedef struct {
    rdt_header_t header;
    uint8_t data[RDT_DATA_SIZE];
} rdt_packet_t;

typedef struct {
    rdt_header_t header;
} rdt_ack_t;

// Packet operations
uint16_t rdt_checksum(const void* data, size_t len);
int rdt_packet_encode(rdt_packet_t* pkt, uint32_t seq, const void* data, size_t len);
int rdt_packet_decode(const void* buffer, size_t len, rdt_packet_t* pkt);
int rdt_packet_validate(const rdt_packet_t* pkt);
int rdt_ack_encode(rdt_ack_t* ack, uint32_t seq);

#endif