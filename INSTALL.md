# PyTriplClust - Setup and Installation Guide

## Installation

### Prerequisites

Before installing, ensure you have:

1. **Python 3.6 or later**
   ```bash
   python3 --version
   ```

2. **CMake 3.12 or later**
   ```bash
   cmake --version
   # If not installed:
   # Ubuntu/Debian: sudo apt-get install cmake
   # macOS: brew install cmake
   # Windows: download from https://cmake.org/download/
   ```

3. **C++ compiler**
   - Linux: GCC or Clang
     ```bash
     sudo apt-get install build-essential
     ```
   - macOS: Xcode Command Line Tools
     ```bash
     xcode-select --install
     ```
   - Windows: Visual Studio or MinGW

4. **NumPy**
   ```bash
   pip install numpy
   ```

5. **pybind11** (will be downloaded automatically if not found)
   ```bash
   pip install pybind11
   ```

### Installation Steps

#### Option 1: Install from source (development mode)

```bash
cd pytriplclust
pip install -e .
```

This installs the package in "editable" mode, so changes to the Python code take effect immediately.

#### Option 2: Install from source (production mode)

```bash
cd pytriplclust
pip install .
```

### Verification

Test the installation:

```bash
python -c "import pytriplclust; print(pytriplclust.__version__)"
```

Run the examples:

```bash
cd examples
python simple_example.py
```

## Usage After Installation

See `README.md` and the `examples/` directory for usage examples.

Quick example:

```python
import numpy as np
import pytriplclust

# Generate some test data
t = np.linspace(0, 4*np.pi, 200)
points = np.column_stack([t*np.cos(t), t*np.sin(t), t])

# Cluster the points
result = pytriplclust.cluster(points, verbose=1)

print(f"Found {len(result.clusters)} clusters")
```
