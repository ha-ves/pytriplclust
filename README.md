# PyTriplClust

Python bindings for the TriplClust curve detection algorithm for 3D/2D point clouds.

## Overview

PyTriplClust is a Python wrapper for the TriplClust algorithm, which detects curves in 3D and 2D point clouds. The algorithm is described in:

> C. Dalitz, J. Wilberg, L. Aymans: "TriplClust: An Algorithm for Curve Detection in 3D Point Clouds."
> Image Processing Online 9, pp. 26-46 (2019)
> https://doi.org/10.5201/ipol.2019.234

## Installation

### Prerequisites

- Python >= 3.6
- CMake >= 3.12
- A C++11 compatible compiler
- NumPy

### Building from source

```bash
# Clone with submodules
git clone --recursive <repository-url>
cd pytriplclust

# Install
pip install .

# Or for development
pip install -e .
```

If you already cloned without `--recursive`:

```bash
git submodule update --init --recursive
```

## Usage

```python
import numpy as np
import pytriplclust

# Load or create your point cloud (Nx3 for 3D, Nx2 for 2D)
points = np.loadtxt('pointcloud.csv', delimiter=',')

# Run TriplClust with default parameters
result = pytriplclust.cluster(points)

# Access results
print(f"Found {len(result.clusters)} clusters")
print(f"Point labels: {result.point_labels}")

# Advanced usage with custom parameters
result = pytriplclust.cluster(
    points,
    r=2.0,              # radius for smoothing (default: auto = 2*dNN)
    k=19,               # number of neighbours for triplet creation
    n=2,                # number of best triplets to use
    alpha=0.03,         # max angle between triplet branches
    s=0.5,              # scaling factor for clustering (default: auto = 0.33*dNN)
    t=-1.0,             # cluster distance threshold (default: auto)
    m=5,                # minimum triplets per cluster
    dmax=-1.0,          # max gap width in triplet (default: none)
    linkage='single',   # linkage method: 'single', 'complete', 'average'
    ordered=False,      # whether points are in chronological order
    verbose=1           # verbosity level (0, 1, or 2)
)
```

## Parameters

- **points**: NumPy array of shape (N, 2) or (N, 3) containing point coordinates
- **r**: Radius for point smoothing. Default: -1 (auto: 2×dNN)
- **k**: Number of neighbours considered in triplet creation. Default: 19
- **n**: Number of best triplets to use per point. Default: 2
- **alpha**: Maximum angle between triplet branches. Default: 0.03
- **s**: Scaling factor for clustering metric. Default: -1 (auto: 0.33×dNN)
- **t**: Threshold for cluster distance. Default: -1 (auto-computed)
- **m**: Minimum number of triplets for a valid cluster. Default: 5
- **dmax**: Maximum gap width within a triplet. Default: -1 (none)
- **linkage**: Hierarchical clustering linkage method. Options: 'single', 'complete', 'average'. Default: 'single'
- **ordered**: Whether points are in chronological order. Default: False
- **verbose**: Verbosity level (0=silent, 1=info, 2=debug). Default: 0

## Result Object

The `cluster()` function returns a `ClusterResult` object with:

- **points**: The input points (Nx2 or Nx3 NumPy array)
- **clusters**: List of clusters, where each cluster is a list of point indices
- **point_labels**: Array of cluster labels for each point (-1 indicates noise/no cluster)

## Example

```python
import numpy as np
import pytriplclust
import matplotlib.pyplot as plt

# Generate sample curve data
t = np.linspace(0, 4*np.pi, 200)
x = t * np.cos(t)
y = t * np.sin(t)
z = t
points = np.column_stack([x, y, z])

# Add noise
points += np.random.normal(0, 0.1, points.shape)

# Detect curves
result = pytriplclust.cluster(points, verbose=1)

# Visualize (for 2D)
if points.shape[1] == 2:
    plt.scatter(points[:, 0], points[:, 1], c=result.point_labels, cmap='tab10')
    plt.colorbar(label='Cluster')
    plt.show()
```

## License

This Python wrapper is distributed under the same license as the original TriplClust implementation. See the LICENSE file for details.

## Citation

If you use this software in your research, please cite the original paper:

```bibtex
@article{dalitz2019triplclust,
  title={TriplClust: An Algorithm for Curve Detection in 3D Point Clouds},
  author={Dalitz, Christoph and Wilberg, Jens and Aymans, Lukas},
  journal={Image Processing Online},
  volume={9},
  pages={26--46},
  year={2019},
  doi={10.5201/ipol.2019.234}
}
```

## Credits

- Original TriplClust C++ implementation: Christoph Dalitz, Jens Wilberg, Lukas Aymans
