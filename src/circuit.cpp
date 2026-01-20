// #include "circuit.hpp"
// #include "simulator.hpp"
// #include <fstream>
// #include <sstream>
// #include <iostream>

// void Circuit::run_from_file(QuantumSimulator& sim, const std::string& filename) {
//     std::ifstream file(filename);
//     if (!file) {
//         std::cerr << "Failed to open circuit file: " << filename << "\n";
//         return;
//     }

//     std::string line;
//     while (std::getline(file, line)) {
//         if (line.empty() || line[0] == '#') continue;

//         std::istringstream iss(line);
//         std::string gate;
//         iss >> gate;

//         if (gate == "H") {
//             int q; iss >> q;
//             sim.H(q);
//         }
//         else if (gate == "X") {
//             int q; iss >> q;
//             sim.X(q);
//         }
//         else if (gate == "Z") {
//             int q; iss >> q;
//             sim.Z(q);
//         }
//         else if (gate == "RX") {
//             int q; double t;
//             iss >> q >> t;
//             sim.RX(q, t);
//         }
//         else if (gate == "RY") {
//             int q; double t;
//             iss >> q >> t;
//             sim.RY(q, t);
//         }
//         else if (gate == "RZ") {
//             int q; double t;
//             iss >> q >> t;
//             sim.RZ(q, t);
//         }
//         else if (gate == "CNOT") {
//             int c, t;
//             iss >> c >> t;
//             sim.CNOT(c, t);
//         }
//         else if (gate == "MEASURE") {
//             auto counts = sim.sample(1024);

//             std::cout << "\nMeasurement Results:\n";
//             for (auto& [k, v] : counts) {
//                 std::cout << k << " : " << v << "\n";
//             }
//         }
//     }
// }
