cmake_minimum_required(VERSION 3.12)
project(pytriplclust)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Python
find_package(Python COMPONENTS Interpreter Development REQUIRED)

# Find pybind11
find_package(pybind11 CONFIG)
if(NOT pybind11_FOUND)
    # If pybind11 is not found, try to download it
    include(FetchContent)
    FetchContent_Declare(
        pybind11
        GIT_REPOSITORY https://github.com/pybind/pybind11.git
        GIT_TAG v2.11.1
    )
    FetchContent_MakeAvailable(pybind11)
endif()

# TriplClust source files (from submodule)
set(TRIPLCLUST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/triplclust/src)

set(TRIPLCLUST_SOURCES
    ${TRIPLCLUST_DIR}/cluster.cpp
    ${TRIPLCLUST_DIR}/triplet.cpp
    ${TRIPLCLUST_DIR}/dnn.cpp
    ${TRIPLCLUST_DIR}/pointcloud.cpp
    ${TRIPLCLUST_DIR}/output.cpp
    ${TRIPLCLUST_DIR}/option.cpp
    ${TRIPLCLUST_DIR}/util.cpp
    ${TRIPLCLUST_DIR}/graph.cpp
    ${TRIPLCLUST_DIR}/hclust/fastcluster.cpp
    ${TRIPLCLUST_DIR}/kdtree/kdtree.cpp
)

# Python bindings source
set(BINDING_SOURCE
    src/bindings.cpp
)

# Create Python module
pybind11_add_module(pytriplclust ${BINDING_SOURCE} ${TRIPLCLUST_SOURCES})

# Include directories
target_include_directories(pytriplclust PRIVATE 
    ${TRIPLCLUST_DIR}
    ${TRIPLCLUST_DIR}/hclust
    ${TRIPLCLUST_DIR}/kdtree
)

# Compiler flags
if(MSVC)
    target_compile_options(pytriplclust PRIVATE /O2 /EHsc)
else()
    target_compile_options(pytriplclust PRIVATE -O2)
endif()
