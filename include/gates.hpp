#pragma once
#include "complex.hpp"
#include <vector>
#include <cstdint>

class Gates {
public:
    static void applyX(std::vector<Complex>& state, uint64_t qubit);
    static void applyZ(std::vector<Complex>& state, uint64_t qubit);
    static void applyH(std::vector<Complex>& state, uint64_t qubit);

    static void applyRX(std::vector<Complex>& state, uint64_t qubit, double theta);
    static void applyRY(std::vector<Complex>& state, uint64_t qubit, double theta);
    static void applyRZ(std::vector<Complex>& state, uint64_t qubit, double theta);

    static void applyCNOT(std::vector<Complex>& state, uint64_t control, uint64_t target);
};
