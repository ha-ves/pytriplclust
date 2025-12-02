#!/usr/bin/env python3
"""
Simple example demonstrating PyTriplClust usage
"""

import numpy as np
import pytriplclust

def generate_spiral_3d(n_points=200, noise=0.1):
    """Generate a 3D spiral with noise"""
    t = np.linspace(0, 4*np.pi, n_points)
    x = t * np.cos(t)
    y = t * np.sin(t)
    z = t
    points = np.column_stack([x, y, z])
    points += np.random.normal(0, noise, points.shape)
    return points

def generate_lines_2d(n_lines=3, points_per_line=50, noise=0.05):
    """Generate multiple lines in 2D with noise"""
    all_points = []
    for i in range(n_lines):
        t = np.linspace(0, 10, points_per_line)
        x = t
        y = i * 2 + t * 0.5
        points = np.column_stack([x, y])
        points += np.random.normal(0, noise, points.shape)
        all_points.append(points)
    return np.vstack(all_points)

def main():
    print("=" * 60)
    print("PyTriplClust Simple Example")
    print("=" * 60)
    
    # Example 1: 3D Spiral
    print("\n1. 3D Spiral Detection")
    print("-" * 60)
    points_3d = generate_spiral_3d(n_points=200, noise=0.1)
    print(f"Input: {points_3d.shape[0]} points in 3D")
    
    result_3d = pytriplclust.cluster(points_3d, verbose=1)
    print(f"Output: {len(result_3d.clusters)} clusters detected")
    for i, cluster in enumerate(result_3d.clusters):
        print(f"  Cluster {i}: {len(cluster)} points")
    
    # Example 2: 2D Lines
    print("\n2. 2D Line Detection")
    print("-" * 60)
    points_2d = generate_lines_2d(n_lines=3, points_per_line=50, noise=0.05)
    print(f"Input: {points_2d.shape[0]} points in 2D")
    
    result_2d = pytriplclust.cluster(points_2d, verbose=1)
    print(f"Output: {len(result_2d.clusters)} clusters detected")
    for i, cluster in enumerate(result_2d.clusters):
        print(f"  Cluster {i}: {len(cluster)} points")
    
    # Example 3: Custom parameters
    print("\n3. Custom Parameters Example")
    print("-" * 60)
    result_custom = pytriplclust.cluster(
        points_3d,
        k=25,           # More neighbours
        n=3,            # More triplets per point
        m=10,           # Larger minimum cluster size
        linkage='complete',
        verbose=1
    )
    print(f"Output: {len(result_custom.clusters)} clusters detected")
    
    print("\n" + "=" * 60)
    print("Examples completed successfully!")
    print("=" * 60)

if __name__ == '__main__':
    main()
