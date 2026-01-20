## 🚀 Project Workflow
### High-Performance Quantum Statevector Simulator (CPU, C++)

---
### 1️⃣ Project Goal & Scope

#### Objective
Build a high-performance quantum statevector simulator in C++ that:
 - Simulates N-qubit statevector (up to ~25 qubits on CPU)
 - Supports quantum gates:
    - Single-qubit: H, X, Y, Z, RX, RY, RZ
    - Two-qubit: CNOT

Uses:
- SIMD vectorization
- OpenMP parallelism
- Cache-friendly memory layout

---
### 2️⃣ Architecture Overview
```
quantum_sim/
├── CMakeLists.txt
├── include/
│   ├── simulator.hpp
│   ├── gates.hpp
│   ├── complex.hpp
│   └── utils.hpp
├── src/
│   ├── simulator.cpp
│   ├── gates.cpp
│   ├── main.cpp
│   └── benchmark.cpp
└── tests/
```

---
### 3️⃣ Core Data Model
#### Statevector Representation
```
// 2^N complex amplitudes

std::vector<std::complex<double>> state;
```
Size:
```
size = 1 << num_qubits
```
Each index = one basis state

---
### 4️⃣ Qubit Indexing Logic (Bitwise)

This is the heart of performance.
For qubit q, the partner index is:
```
partner = i ^ (1ULL << q);
```
Check if qubit is 0 or 1:
```
if ((i >> q) & 1) { ... }
```

This avoids matrix multiplication entirely.

---
### 5️⃣ Gate Implementation Strategy
#### Single-Qubit Gate Template
For gate matrix:
```
| a  b |
| c  d |
```
Apply to each pair of amplitudes:
```
i0 = i where bit q = 0
i1 = i0 | (1 << q)

ψ[i0]' = a*ψ[i0] + b*ψ[i1]
ψ[i1]' = c*ψ[i0] + d*ψ[i1]
```

---
### 6️⃣ Parallelism with OpenMP

Parallelize over half the statevector:
```
#pragma omp parallel for schedule(static)
for (uint64_t i = 0; i < size; i++) {
    if (((i >> q) & 1) == 0) {
        // operate on i and partner
    }
}
```

Key idea:
- Each thread processes independent amplitude pairs
- No race conditions

---
### 7️⃣ SIMD Vectorization
#### Goal
Process multiple amplitudes per CPU instruction.

#### Options:
- AVX2 (4 doubles at once)
- AVX-512 (8 doubles at once)

#### Layout:
```
struct Complex {
    double re, im;
};
```

Then load with:
```
__m256d real = _mm256_load_pd(...)
__m256d imag = _mm256_load_pd(...)
```

Or use compiler auto-vectorization:
```
-O3 -march=native
```

---
### 8️⃣ Cache-Friendly Memory Access
#### Key tricks:
- Loop in contiguous memory order
- Avoid random jumps
- Align memory
```
std::vector<Complex, aligned_allocator<Complex, 32>> state;
```

---
### 9️⃣ Gate Set Implementation
#### Gates to implement
```
Gate    |   Implementation
X	    |   swap amplitudes
Z	    |   flip sign
Y	    |   swap + phase
H	    |   (a+b)/√2
RX	    |   rotation matrix
RY	    |   rotation matrix
RZ	    |   phase shift
CNOT    |   conditional swap
```

---
### 🔟 Benchmarking & Profiling
#### Benchmark Program
##### Test:
- 20, 22, 24, 25 qubits
- Random circuit depth = 100

##### Measure:
- Gate throughput (gates/sec)
- Time per layer
- Scaling vs threads

##### Use:
- perf
- vtune
- gprof

---
### 1️⃣1️⃣ Build System
#### CMake
```
set(CMAKE_CXX_FLAGS "-O3 -march=native -fopenmp")
```

---
### 1️⃣2️⃣ Validation
- Compare with:
    - Qiskit Aer (small qubits)
    - Exact results for Bell state, GHZ
- Probability normalization check

---
### 1️⃣3️⃣ Final Deliverables
#### Output

- CLI simulator:
```
./qsim --qubits 25 --circuit bell.qc
```
- Benchmark tool:
```
./benchmark --qubits 24 --depth 100
```

---
### 1️⃣4️⃣ Resume Line (Polished)

Built a high-performance quantum statevector simulator in C++ with OpenMP and SIMD acceleration supporting 25+ qubits and custom quantum circuits.

---