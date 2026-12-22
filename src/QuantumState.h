#ifndef QUANTUM_STATE
#define QUANTUM_STATE

#include <vector>
#include <complex>
#include <iostream>
#include <cmath>
#include <cstddef>

class QuantumState {
    public:
    QuantumState(int num_qubits);
    int getNumQubits() const;
    const std::vector<std::complex<double>>& getAmplitudes() const;
    double probability(std::size_t) const;
    double totalProbability() const;
    void printState() const;

    private:
    int num_qubits_;
    std::vector<std::complex<double>> amplitudes_;
};

#endif