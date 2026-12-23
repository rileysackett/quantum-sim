#define _USE_MATH_DEFINES
#ifndef QUANTUM_STATE
#define QUANTUM_STATE

#include <vector>
#include <complex>
#include <iostream>
#include <cmath>
#include <cstddef>
#include <stdexcept>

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

    private:
    int num_qubits_;
    std::vector<std::complex<double>> amplitudes_;
    void applyPhase(int qubit, std::complex<double> phase);
    void checkQubit(int);
};

#endif