#include "rdt.h"
#include "utils.h"
#include <stdio.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <output_file>\n", argv[0]);
        return 1;
    }
    
    rdt_connection_t* conn = rdt_create(8001);
    if (!conn) {
        printf("Failed to create RDT connection\n");
        return 1;
    }
    
    printf("Waiting for file transfer on port 8001...\n");
    printf("Output file: %s\n", argv[1]);
    
    int result = rdt_receive_file(conn, argv[1]);
    
    if (result == RDT_SUCCESS) {
        printf("File received successfully: %s\n", argv[1]);
    } else {
        printf("File transfer failed\n");
    }
    
    rdt_destroy(conn);
    return 0;
}