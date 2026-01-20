#include "simulator.hpp"
#include <iostream>

int main(int argc, char** argv) {
    // Check if we provided the number of qubits
    if (argc < 2) {
        std::cout << "Usage: ./qsim <num_qubits>\n";
        return 0;
    }

    int qubits = std::stoi(argv[1]);

    // Initialize Simulator
    QuantumSimulator sim(qubits);

    // Manually define a circuit (e.g., Bell State on first two qubits)
    if (qubits >= 2) {
        sim.H(0);
        sim.CNOT(0, 1);
    }

    std::cout << "Final Statevector (First 16 amplitudes):\n";
    sim.print_state(16);

    // Measure the result
    // auto counts = sim.sample(1024);
    // std::cout << "\nMeasurement Results (1024 shots):\n";
    // for (auto const& [bitstring, count] : counts) {
    //     std::cout << bitstring << " : " << count << "\n";
    // }

    return 0;
}