#pragma once
#include "complex.hpp"
#include <vector>
#include <cstdint>
// #include <random>
// #include <string>
// #include <unordered_map>

class QuantumSimulator {
public:
    QuantumSimulator(uint64_t num_qubits);

    void reset();
    void normalize();

    void X(uint64_t qubit);
    void Z(uint64_t qubit);
    void H(uint64_t qubit);

    void RX(uint64_t qubit, double theta);
    void RY(uint64_t qubit, double theta);
    void RZ(uint64_t qubit, double theta);

    void CNOT(uint64_t control, uint64_t target);

    void print_state(uint64_t max = 16) const;

    // uint64_t measure();
    // std::unordered_map<std::string, uint64_t> sample(uint64_t shots);
    // std::string index_to_bitstring(uint64_t index) const;

    uint64_t get_num_qubits() const { return num_qubits; }
    uint64_t size() const { return state.size(); }

private:
    uint64_t num_qubits;
    std::vector<Complex> state;
};

