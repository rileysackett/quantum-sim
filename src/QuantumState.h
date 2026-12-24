#define _USE_MATH_DEFINES
#ifndef QUANTUM_STATE
#define QUANTUM_STATE

#include <vector>
#include <complex>
#include <iostream>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <random>
#include <algorithm>

class QuantumState {
    public:
    //state vector
    QuantumState(int num_qubits);
    int getNumQubits() const;
    const std::vector<std::complex<double>>& getAmplitudes() const;
    void setAmplitudes(int,std::complex<double>);
    bool isNormalized() const;
    double probability(std::size_t) const;
    double totalProbability() const;
    void printState() const;
    //gates
    void x(int);
    void y(int);
    void z(int);
    void h(int);
    void cnot(int,int);
    void s(int);
    void t(int);
    void cz(int,int);
    void phase(int,double);
    //measurement
    std::size_t measure();
    std::size_t measure(int qubit);
    std::vector<std::size_t> sample(std::size_t);
    private:
    int num_qubits_;
    std::vector<std::complex<double>> amplitudes_;
    std::mt19937 rng_;
    void applyPhase(int qubit, std::complex<double> phase);
    void checkQubit(int);
    double randomUnit();
};

#endif