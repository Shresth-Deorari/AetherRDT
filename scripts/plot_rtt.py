#!/usr/bin/env python3
"""
RTT Performance Visualization Script
Generates plots showing RTT adaptation and window size behavior
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

def plot_rtt_analysis(csv_file='logs/rtt_trace.csv'):
    # Read RTT data
    df = pd.read_csv(csv_file)
    
    # Create subplots
    fig, (ax1, ax2, ax3) = plt.subplots(3, 1, figsize=(12, 10))
    
    # Plot 1: RTT over time
    ax1.plot(df['seq_num'], df['rtt_ms'], 'b-', linewidth=1.5, alpha=0.7, label='Sample RTT')
    ax1.plot(df['seq_num'], df['rtt_ms'].rolling(window=5).mean(), 'r-', linewidth=2, label='Estimated RTT (5-packet avg)')
    ax1.set_ylabel('RTT (ms)')
    ax1.set_title('Adaptive RTT Estimation Performance')
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    
    # Plot 2: Window size adaptation
    ax2.plot(df['seq_num'], df['window_size'], 'g-', linewidth=2, marker='o', markersize=3)
    ax2.set_ylabel('Window Size (packets)')
    ax2.set_title('Congestion Window Adaptation (AIMD)')
    ax2.grid(True, alpha=0.3)
    
    # Plot 3: RTT vs Window Size correlation
    ax3.scatter(df['window_size'], df['rtt_ms'], alpha=0.6, c=df['seq_num'], cmap='viridis')
    ax3.set_xlabel('Window Size (packets)')
    ax3.set_ylabel('RTT (ms)')
    ax3.set_title('RTT vs Window Size Correlation')
    ax3.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('docs/rtt_performance.png', dpi=300, bbox_inches='tight')
    plt.show()
    
    # Print statistics
    print("=== RTT Performance Statistics ===")
    print(f"Mean RTT: {df['rtt_ms'].mean():.2f} ms")
    print(f"RTT Std Dev: {df['rtt_ms'].std():.2f} ms")
    print(f"RTT Range: {df['rtt_ms'].min():.0f} - {df['rtt_ms'].max():.0f} ms")
    print(f"Avg Window Size: {df['window_size'].mean():.1f} packets")
    print(f"Max Window Size: {df['window_size'].max()} packets")

if __name__ == '__main__':
    plot_rtt_analysis()