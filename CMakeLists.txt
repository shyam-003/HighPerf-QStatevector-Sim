cmake_minimum_required(VERSION 3.16)
project(quantum_sim)

# Add these lines to fix the linking error
link_directories(/opt/homebrew/opt/llvm/lib)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -L/opt/homebrew/opt/llvm/lib -Wl,-rpath,/opt/homebrew/opt/llvm/lib")

set(CMAKE_CXX_STANDARD 17)

# Force Homebrew LLVM
set(CMAKE_C_COMPILER /opt/homebrew/opt/llvm/bin/clang)
set(CMAKE_CXX_COMPILER /opt/homebrew/opt/llvm/bin/clang++)

# Optimization
set(CMAKE_CXX_FLAGS "-O3 -march=native")

# OpenMP (Homebrew)
set(OpenMP_CXX_FLAGS "-fopenmp")
set(OpenMP_CXX_LIB_NAMES "omp")
set(OpenMP_omp_LIBRARY "/opt/homebrew/opt/libomp/lib/libomp.dylib")

find_package(OpenMP REQUIRED)

include_directories(include)
include_directories(/opt/homebrew/opt/libomp/include)

add_executable(qsim
    src/main.cpp
    src/simulator.cpp
    src/gates.cpp
)

add_executable(benchmark
    src/benchmark.cpp
    src/simulator.cpp
    src/gates.cpp
)

# Explicitly link OpenMP runtime
target_link_libraries(qsim PRIVATE OpenMP::OpenMP_CXX)
target_link_libraries(benchmark PRIVATE OpenMP::OpenMP_CXX)
