#include "QuantumState.h"

QuantumState::QuantumState(int num_qubits) {
    num_qubits_ = num_qubits;
    amplitudes_.assign(std::size_t{1} << num_qubits_, 0.0);
    amplitudes_[0] = 1.0;
}

int QuantumState::getNumQubits() const {
    return num_qubits_;
}

const std::vector<std::complex<double>>& QuantumState::getAmplitudes() const {
    return amplitudes_;
}

double QuantumState::probability(std::size_t index) const {
    return std::norm(amplitudes_.at(index));
}

double QuantumState::totalProbability() const {
    double sum = 0;
    for(std::size_t i = 0; i < amplitudes_.size(); i++) {
        sum += probability(i);
    }
    return sum;
}

void QuantumState::printState() const {
    for(std::size_t i = 0; i < amplitudes_.size(); ++i) {
        if (i > 0) {
            std::cout << " + ";
        }
        std::cout << "(" << amplitudes_.at(i).real() << " + " << amplitudes_.at(i).imag() << "i)|";
        for (int q = num_qubits_ - 1; q >= 0; --q) {
            std::cout << ((i >> q) & 1);
        }
        std::cout << ">";
    }
    std::cout << std::endl;
}

void QuantumState::x(int qubit) {
    if((qubit < 0) || (qubit >= num_qubits_)) {throw std::invalid_argument("Invalid qubit index");}
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        size_t j = i ^ (std::size_t{1} << qubit);
        if (j >= i) {continue;}
        std::complex<double> tmpAmp = amplitudes_.at(i);
        amplitudes_.at(i) = amplitudes_.at(j);
        amplitudes_.at(j) = tmpAmp;
    }
}