#include "simulator.hpp"
#include "gates.hpp"
#include <iostream>
#include <cmath>
#include <random>
#include <unordered_map>
#include <vector>

QuantumSimulator::QuantumSimulator(uint64_t nq) : num_qubits(nq) {
    state.resize(1ULL << num_qubits);
    reset();
}

void QuantumSimulator::reset() {
    for (auto& amp : state) {
        amp = Complex(0, 0);
    }
    state[0] = Complex(1, 0);  // |000...0>
}

void QuantumSimulator::normalize() {
    double norm = 0;
    for (auto& a : state) {
        norm += a.re * a.re + a.im * a.im;
    }

    norm = std::sqrt(norm);
    for (auto& a : state) {
        a.re /= norm;
        a.im /= norm;
    }
}

void QuantumSimulator::X(uint64_t qubit) { Gates::applyX(state, qubit); }
void QuantumSimulator::Z(uint64_t qubit) { Gates::applyZ(state, qubit); }
void QuantumSimulator::H(uint64_t qubit) { Gates::applyH(state, qubit); }

void QuantumSimulator::RX(uint64_t qubit, double theta) { Gates::applyRX(state, qubit, theta); }
void QuantumSimulator::RY(uint64_t qubit, double theta) { Gates::applyRY(state, qubit, theta); }
void QuantumSimulator::RZ(uint64_t qubit, double theta) { Gates::applyRZ(state, qubit, theta); }

void QuantumSimulator::CNOT(uint64_t control, uint64_t target) { Gates::applyCNOT(state, control, target); }

void QuantumSimulator::print_state(uint64_t max) const {
    for (uint64_t i = 0; i < state.size() && i < max; i++) {
        std::cout << i << ": (" << state[i].re << ", " << state[i].im << ")\n";
    }
}

// uint64_t QuantumSimulator::measure() {
//     std::vector<double> probs(state.size());
//     double sum = 0;
//     for (uint64_t i = 0; i < state.size(); i++) {
//         probs[i] = state[i].re * state[i].re + state[i].im * state[i].im;
//         sum += probs[i];
//     }
//     // Normalize probs
//     for (auto& p : probs) p /= sum;
//     std::random_device rd;
//     std::mt19937 gen(rd());
//     std::discrete_distribution<uint64_t> dist(probs.begin(), probs.end());
//     uint64_t result = dist(gen);
//     // Collapse state
//     for (auto& amp : state) amp = Complex(0, 0);
//     state[result] = Complex(1, 0);
//     return result;
// }

// std::string QuantumSimulator::index_to_bitstring(uint64_t index) const {
//     std::string s;
//     for (int i = num_qubits - 1; i >= 0; i--) {
//         s += ((index >> i) & 1) ? '1' : '0';
//     }
//     return s;
// }

// std::unordered_map<std::string, uint64_t> QuantumSimulator::sample(uint64_t shots) {
//     std::unordered_map<std::string, uint64_t> counts;
//     for (uint64_t i = 0; i < shots; i++) {
//         uint64_t r = measure();
//         counts[index_to_bitstring(r)]++;
//     }
//     return counts;
// }