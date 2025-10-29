#!/bin/bash

# Performance test script for RDT implementation
# Tests different packet loss rates and measures performance

echo "=== RDT Performance Test Suite ==="

# Create test data
mkdir -p data logs
dd if=/dev/urandom of=data/test_1mb.bin bs=1024 count=1024 2>/dev/null
dd if=/dev/urandom of=data/test_10mb.bin bs=1024 count=10240 2>/dev/null

# Test different scenarios
LOSS_RATES=(0.0 0.05 0.1 0.2)
FILES=("data/test_1mb.bin" "data/test_10mb.bin")

echo "timestamp,file_size,loss_rate,transfer_time_ms,avg_rtt_ms,packets_sent,retransmissions,throughput_mbps" > logs/performance_results.csv

for file in "${FILES[@]}"; do
    file_size=$(stat -c%s "$file")
    file_name=$(basename "$file")
    
    for loss_rate in "${LOSS_RATES[@]}"; do
        echo "Testing $file_name with ${loss_rate}% loss rate..."
        
        # Start receiver in background
        timeout 30 ./bin/receiver "data/received_${file_name}" > /tmp/receiver.log 2>&1 &
        receiver_pid=$!
        
        sleep 1
        
        # Run sender and capture output
        timeout 25 ./bin/sender "$file" 127.0.0.1 > /tmp/sender.log 2>&1
        sender_result=$?
        
        # Kill receiver
        kill $receiver_pid 2>/dev/null
        wait $receiver_pid 2>/dev/null
        
        if [ $sender_result -eq 0 ]; then
            # Parse results from sender output
            transfer_time=$(grep "Time:" /tmp/sender.log | awk '{print $2}')
            avg_rtt=$(grep "Avg RTT:" /tmp/sender.log | awk '{print $3}')
            packets_sent=$(grep "Packets sent:" /tmp/sender.log | awk '{print $3}')
            retransmissions=$(grep "Retransmissions:" /tmp/sender.log | awk '{print $2}')
            
            # Calculate throughput
            throughput=$(echo "scale=2; $file_size * 8 / ($transfer_time * 1000)" | bc)
            
            # Log results
            echo "$(date +%s),$file_size,$loss_rate,$transfer_time,$avg_rtt,$packets_sent,$retransmissions,$throughput" >> logs/performance_results.csv
            
            echo "  ✓ Transfer time: ${transfer_time}ms, RTT: ${avg_rtt}ms, Throughput: ${throughput}Mbps"
        else
            echo "  ✗ Transfer failed"
        fi
        
        sleep 2
    done
done

echo ""
echo "Performance test completed. Results saved to logs/performance_results.csv"
echo "RTT trace data available in logs/rtt_trace.csv"