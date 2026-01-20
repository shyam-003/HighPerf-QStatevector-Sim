#include "simulator.hpp"
#include <iostream>
#include <chrono>
#include <omp.h>

int main() {
    uint64_t qubits = 24;
    uint64_t depth = 100;

    int max_threads = omp_get_max_threads();

    std::cout << "Quantum Statevector Simulator Thread Scaling Benchmark\n";
    std::cout << "Qubits: " << qubits << "\n";
    std::cout << "Circuit depth: " << depth << "\n";
    std::cout << "Max threads: " << max_threads << "\n\n";

    std::cout << "Threads\tTime (sec)\tSpeedup\n";

    double base_time = 0.0;

    for (int threads = 1; threads <= max_threads; threads *= 2) {
        omp_set_num_threads(threads);

        QuantumSimulator sim(qubits);

        auto start = std::chrono::high_resolution_clock::now();

        for (uint64_t d = 0; d < depth; d++) {
            for (uint64_t q = 0; q < qubits; q++) {
                sim.H(q);
            }
            for (uint64_t q = 0; q < qubits - 1; q++) {
                sim.CNOT(q, q + 1);
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        double time = std::chrono::duration<double>(end - start).count();

        if (threads == 1) base_time = time;

        double speedup = base_time / time;

        std::cout << threads << "\t"
                  << time << "\t\t"
                  << speedup << "x\n";
    }

    return 0;
}
