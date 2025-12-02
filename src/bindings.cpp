#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/numpy.h>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>

#include "pointcloud.h"
#include "cluster.h"
#include "triplet.h"
#include "dnn.h"
#include "util.h"
#include "graph.h"

namespace py = pybind11;

// Helper function to create PointCloud from numpy array
PointCloud pointcloud_from_numpy(py::array_t<double> points, bool ordered = false) {
    auto buf = points.request();
    
    if (buf.ndim != 2 || (buf.shape[1] != 2 && buf.shape[1] != 3)) {
        throw std::runtime_error("Input must be a 2D array with 2 or 3 columns (x, y, z)");
    }
    
    PointCloud cloud;
    cloud.setOrdered(ordered);
    cloud.set2d(buf.shape[1] == 2);
    
    double *ptr = static_cast<double *>(buf.ptr);
    size_t n_points = buf.shape[0];
    size_t n_dims = buf.shape[1];
    
    for (size_t i = 0; i < n_points; i++) {
        if (n_dims == 3) {
            cloud.push_back(Point(ptr[i * 3], ptr[i * 3 + 1], ptr[i * 3 + 2]));
        } else {
            cloud.push_back(Point(ptr[i * 2], ptr[i * 2 + 1], 0.0));
        }
    }
    
    return cloud;
}

// Helper function to convert PointCloud to numpy array
py::array_t<double> pointcloud_to_numpy(const PointCloud& cloud) {
    size_t n_points = cloud.size();
    size_t n_dims = cloud.is2d() ? 2 : 3;
    
    py::array_t<double> result({n_points, n_dims});
    auto buf = result.request();
    double *ptr = static_cast<double *>(buf.ptr);
    
    for (size_t i = 0; i < n_points; i++) {
        ptr[i * n_dims] = cloud[i].x;
        ptr[i * n_dims + 1] = cloud[i].y;
        if (n_dims == 3) {
            ptr[i * n_dims + 2] = cloud[i].z;
        }
    }
    
    return result;
}

// Python-friendly cluster result structure
struct ClusterResult {
    py::array_t<double> points;
    std::vector<std::vector<size_t>> clusters;
    std::vector<size_t> point_labels;
};

// Main clustering function
ClusterResult triplclust(
    py::array_t<double> points,
    double r = -1.0,           // radius for smoothing (-1 means auto: 2*dNN)
    size_t k = 19,             // number of neighbours in triplet creation
    size_t n = 2,              // number of best triplets to use
    double alpha = 0.03,       // max angle between triplet branches
    double s = -1.0,           // scaling factor for clustering (-1 means auto: 0.33*dNN)
    double t = -1.0,           // best cluster distance (-1 means auto)
    size_t m = 5,              // minimum number of triplets per cluster
    double dmax = -1.0,        // max gap width within triplet (-1 means none)
    std::string linkage = "single",  // linkage method
    bool ordered = false,      // interpret points as ordered
    int verbose = 0            // verbosity level
) {
    // Parse linkage method
    Linkage link_method = SINGLE;
    if (linkage == "complete") {
        link_method = COMPLETE;
    } else if (linkage == "average") {
        link_method = AVERAGE;
    }
    
    // Load point cloud
    PointCloud cloud_xyz = pointcloud_from_numpy(points, ordered);
    
    if (cloud_xyz.size() == 0) {
        throw std::runtime_error("Empty point cloud");
    }
    
    // Compute dNN if needed
    bool compute_r_auto = (r < 0);
    bool compute_s_auto = (s < 0);
    bool compute_t_auto = (t < 0);
    double dnn = 0.0;
    
    if (compute_r_auto || compute_s_auto || dmax > 0) {
        dnn = std::sqrt(first_quartile(cloud_xyz));
        if (verbose > 0) {
            py::print("[Info] computed dNN:", dnn);
        }
        if (dnn == 0.0) {
            throw std::runtime_error("dNN computed as zero. Remove duplicate points.");
        }
        
        if (compute_r_auto) {
            r = 2.0 * dnn;
            if (verbose > 0) {
                py::print("[Info] auto radius r:", r);
            }
        }
        if (compute_s_auto) {
            s = 0.33 * dnn;
            if (verbose > 0) {
                py::print("[Info] auto scale s:", s);
            }
        }
    }
    
    // Step 1: Smoothing
    PointCloud cloud_xyz_smooth;
    smoothen_cloud(cloud_xyz, cloud_xyz_smooth, r);
    
    // Step 2: Generate triplets
    std::vector<triplet> triplets;
    generate_triplets(cloud_xyz_smooth, triplets, k, n, alpha);
    
    // Step 3: Hierarchical clustering
    cluster_group cl_group;
    bool is_dmax = (dmax > 0);
    if (is_dmax && dnn > 0) {
        // dmax is specified as multiple of dnn if > 0
        // (already computed above)
    }
    compute_hc(cloud_xyz_smooth, cl_group, triplets, s, t, compute_t_auto, 
               dmax, is_dmax, link_method, verbose);
    
    // Step 4: Cleanup
    cleanup_cluster_group(cl_group, m, verbose);
    cluster_triplets_to_points(triplets, cl_group);
    
    // Optionally split at gaps
    if (is_dmax) {
        cluster_group cleaned_up_cluster_group;
        for (auto cl = cl_group.begin(); cl != cl_group.end(); ++cl) {
            max_step(cleaned_up_cluster_group, *cl, cloud_xyz, dmax, m + 2);
        }
        cl_group = cleaned_up_cluster_group;
    }
    
    // Add cluster labels to points
    add_clusters(cloud_xyz, cl_group, false);
    
    // Prepare result
    ClusterResult result;
    result.points = pointcloud_to_numpy(cloud_xyz);
    result.clusters = cl_group;
    
    // Create point labels (first cluster ID for each point, -1 for noise)
    result.point_labels.resize(cloud_xyz.size(), -1);
    for (size_t i = 0; i < cloud_xyz.size(); i++) {
        if (!cloud_xyz[i].cluster_ids.empty()) {
            result.point_labels[i] = *cloud_xyz[i].cluster_ids.begin();
        }
    }
    
    return result;
}

PYBIND11_MODULE(pytriplclust, m) {
    m.doc() = "Python bindings for TriplClust curve detection algorithm";
    
    py::class_<ClusterResult>(m, "ClusterResult")
        .def_readonly("points", &ClusterResult::points, "Point coordinates (Nx2 or Nx3 array)")
        .def_readonly("clusters", &ClusterResult::clusters, "List of clusters, each containing point indices")
        .def_readonly("point_labels", &ClusterResult::point_labels, "Cluster label for each point (-1 for noise)");
    
    m.def("cluster", &triplclust, 
          "Detect curves in 3D/2D point clouds using TriplClust algorithm",
          py::arg("points"),
          py::arg("r") = -1.0,
          py::arg("k") = 19,
          py::arg("n") = 2,
          py::arg("alpha") = 0.03,
          py::arg("s") = -1.0,
          py::arg("t") = -1.0,
          py::arg("m") = 5,
          py::arg("dmax") = -1.0,
          py::arg("linkage") = "single",
          py::arg("ordered") = false,
          py::arg("verbose") = 0);
    
    m.attr("__version__") = "0.1.0";
}
