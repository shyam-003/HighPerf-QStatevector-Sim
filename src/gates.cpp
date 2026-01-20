#include "gates.hpp"
#include <cmath>
#include <omp.h>
#include <arm_neon.h>

void Gates::applyX(std::vector<Complex>& state, uint64_t qubit) {
    uint64_t size = state.size();

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if (((i >> qubit) & 1) == 0) {
            uint64_t j = i ^ (1ULL << qubit);
            std::swap(state[i], state[j]);
        }
    }
}

void Gates::applyZ(std::vector<Complex>& state, uint64_t qubit) {
    uint64_t size = state.size();

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if ((i >> qubit) & 1) {
            state[i].re *= -1;
            state[i].im *= -1;
        }
    }
}

void Gates::applyH(std::vector<Complex>& state, uint64_t qubit) {
    uint64_t size = state.size();
    const double inv = 1.0 / std::sqrt(2);
    float64x2_t vinv = vdupq_n_f64(inv);

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if (((i >> qubit) & 1) == 0) {
            uint64_t j = i ^ (1ULL << qubit);

            float64x2_t a = vld1q_f64(&state[i].re);
            float64x2_t b = vld1q_f64(&state[j].re);

            float64x2_t sum  = vaddq_f64(a, b);
            float64x2_t diff = vsubq_f64(a, b);
            
            sum  = vmulq_f64(sum, vinv);
            diff = vmulq_f64(diff, vinv);

            vst1q_f64(&state[i].re, sum);
            vst1q_f64(&state[j].re, diff);
        }
    }
}

void Gates::applyRX(std::vector<Complex>& state, uint64_t qubit, double theta) {
    double c = std::cos(theta / 2);
    double s = std::sin(theta / 2);

    uint64_t size = state.size();

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if (((i >> qubit) & 1) == 0) {
            uint64_t j = i ^ (1ULL << qubit);

            Complex a = state[i];
            Complex b = state[j];

            state[i] = a * c + Complex(0, -s) * b;
            state[j] = Complex(0, -s) * a + b * c;
        }
    }
}

void Gates::applyRY(std::vector<Complex>& state, uint64_t qubit, double theta) {
    double c = std::cos(theta / 2);
    double s = std::sin(theta / 2);

    uint64_t size = state.size();

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if (((i >> qubit) & 1) == 0) {
            uint64_t j = i ^ (1ULL << qubit);

            Complex a = state[i];
            Complex b = state[j];

            state[i] = a * c - b * s;
            state[j] = a * s + b * c;
        }
    }
}

void Gates::applyRZ(std::vector<Complex>& state, uint64_t qubit, double theta) {
    double c = std::cos(theta / 2);
    double s = std::sin(theta / 2);

    uint64_t size = state.size();

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if (((i >> qubit) & 1) == 0) {
            state[i] = state[i] * Complex(c, -s);
        } else {
            state[i] = state[i] * Complex(c, s);
        }
    }
}

void Gates::applyCNOT(std::vector<Complex>& state, uint64_t control, uint64_t target) {
    uint64_t size = state.size();

    #pragma omp parallel for schedule(static)
    for (uint64_t i = 0; i < size; i++) {
        if (((i >> control) & 1) && (((i >> target) & 1) == 0)) {
            uint64_t j = i ^ (1ULL << target);
            std::swap(state[i], state[j]);
        }
    }
}

