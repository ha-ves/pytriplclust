#!/usr/bin/env python3
"""
Example demonstrating loading data from CSV and using PyTriplClust
"""

import numpy as np
import pytriplclust
import sys

def main():
    if len(sys.argv) < 2:
        print("Usage: python csv_example.py <input.csv> [delimiter]")
        print("Example: python csv_example.py data.csv ','")
        sys.exit(1)
    
    input_file = sys.argv[1]
    delimiter = sys.argv[2] if len(sys.argv) > 2 else ' '
    
    print(f"Loading point cloud from: {input_file}")
    print(f"Using delimiter: '{delimiter}'")
    
    try:
        # Load CSV file (skip comment lines starting with #)
        points = []
        with open(input_file, 'r') as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith('#'):
                    continue
                coords = [float(x) for x in line.split(delimiter) if x]
                points.append(coords)
        
        points = np.array(points)
        print(f"Loaded {points.shape[0]} points with {points.shape[1]} dimensions")
        
        # Run TriplClust
        print("\nRunning TriplClust...")
        result = pytriplclust.cluster(points, verbose=1)
        
        print(f"\nResults:")
        print(f"  Total clusters: {len(result.clusters)}")
        print(f"  Cluster sizes:")
        for i, cluster in enumerate(result.clusters):
            print(f"    Cluster {i}: {len(cluster)} points")
        
        # Count noise points
        noise_count = sum(1 for label in result.point_labels if label == -1)
        print(f"  Noise points: {noise_count}")
        
        # Save results
        output_file = input_file.rsplit('.', 1)[0] + '_clustered.csv'
        print(f"\nSaving results to: {output_file}")
        
        with open(output_file, 'w') as f:
            # Write header
            if points.shape[1] == 2:
                f.write("# x, y, cluster\n")
            else:
                f.write("# x, y, z, cluster\n")
            
            # Write data
            for i, (point, label) in enumerate(zip(points, result.point_labels)):
                coords = ','.join(f"{x:.6f}" for x in point)
                f.write(f"{coords},{label}\n")
        
        print("Done!")
        
    except FileNotFoundError:
        print(f"Error: File '{input_file}' not found")
        sys.exit(1)
    except Exception as e:
        print(f"Error: {e}")
        sys.exit(1)

if __name__ == '__main__':
    main()
