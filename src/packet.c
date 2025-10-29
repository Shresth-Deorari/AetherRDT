#include "packet.h"
#include "utils.h"
#include <string.h>
#include <arpa/inet.h>

uint16_t rdt_checksum(const void* data, size_t len) {
    const uint16_t* buf = (const uint16_t*)data;
    uint32_t sum = 0;
    
    while (len > 1) {
        sum += *buf++;
        len -= 2;
    }
    
    if (len == 1) {
        sum += *(uint8_t*)buf;
    }
    
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return ~sum;
}

int rdt_packet_encode(rdt_packet_t* pkt, uint32_t seq, const void* data, size_t len) {
    if (len > RDT_DATA_SIZE) return RDT_ERROR;
    
    pkt->header.seq_num = htonl(seq);
    pkt->header.length = htons(len);
    pkt->header.timestamp = htonl(rdt_get_timestamp_ms());
    
    if (data && len > 0) {
        memcpy(pkt->data, data, len);
    }
    
    pkt->header.checksum = 0;
    pkt->header.checksum = rdt_checksum(pkt, RDT_HEADER_SIZE + len);
    
    return RDT_SUCCESS;
}

int rdt_packet_decode(const void* buffer, size_t len, rdt_packet_t* pkt) {
    if (len < RDT_HEADER_SIZE) return RDT_ERROR;
    
    memcpy(pkt, buffer, len);
    
    pkt->header.seq_num = ntohl(pkt->header.seq_num);
    pkt->header.length = ntohs(pkt->header.length);
    pkt->header.timestamp = ntohl(pkt->header.timestamp);
    
    return RDT_SUCCESS;
}

int rdt_packet_validate(const rdt_packet_t* pkt) {
    rdt_packet_t temp = *pkt;
    uint16_t received_checksum = temp.header.checksum;
    
    temp.header.checksum = 0;
    uint16_t calculated_checksum = rdt_checksum(&temp, RDT_HEADER_SIZE + temp.header.length);
    
    return (received_checksum == calculated_checksum) ? RDT_SUCCESS : RDT_ERROR;
}

int rdt_ack_encode(rdt_ack_t* ack, uint32_t seq) {
    ack->header.seq_num = htonl(seq);
    ack->header.length = 0;
    ack->header.timestamp = htonl(rdt_get_timestamp_ms());
    ack->header.checksum = 0;
    ack->header.checksum = rdt_checksum(ack, RDT_HEADER_SIZE);
    
    return RDT_SUCCESS;
}