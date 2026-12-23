#include "QuantumState.h"

QuantumState::QuantumState(int num_qubits) {
    if((num_qubits > 16) || (num_qubits < 1)) {throw std::invalid_argument("Invalid number of qubits. Acceptable range: 1-16");}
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

void QuantumState::setAmplitudes(int index,std::complex<double> amplitude) {
    amplitudes_.at(index) = amplitude;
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

bool QuantumState::isNormalized() const {
    return std::abs(totalProbability() - 1.0) < 1e-12;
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

void QuantumState::checkQubit(int qubit) {
    if((qubit < 0) || (qubit >= num_qubits_)) {throw std::invalid_argument("Invalid qubit index");}
}

void QuantumState::applyPhase(int qubit, std::complex<double> phase) {
    checkQubit(qubit);
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        if (((i >> qubit) & 1) == 1) {
            amplitudes_.at(i) *= phase;
        }
    }
}

void QuantumState::x(int qubit) {
    checkQubit(qubit);
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        size_t j = i ^ (std::size_t{1} << qubit);
        if (j >= i) {continue;}
        std::complex<double> tmpAmp = amplitudes_.at(i);
        amplitudes_.at(i) = amplitudes_.at(j);
        amplitudes_.at(j) = tmpAmp;
    }
}

void QuantumState::y(int qubit) {
    std::complex<double> w(0,1);
    std::complex<double> nw(0,-1);
    checkQubit(qubit);
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        size_t j = i ^ (std::size_t{1} << qubit);
        if (j >= i) {continue;}
        std::complex<double> tmpAmp = amplitudes_.at(i);
        amplitudes_.at(i) = amplitudes_.at(j) * w;
        amplitudes_.at(j) = tmpAmp * nw;
    }
}

void QuantumState::z(int qubit) {
    applyPhase(qubit, -1.0);
}

void QuantumState::h(int qubit) {
    const double amp = 1.0/std::sqrt(2);
    checkQubit(qubit);
        for(size_t i = 0; i < amplitudes_.size(); i++) {
        size_t j = i ^ (std::size_t{1} << qubit);
        if (j >= i) {continue;}
        std::complex<double> a = amplitudes_.at(j);
        std::complex<double> b = amplitudes_.at(i);
        amplitudes_.at(j) = (a+b)*amp;
        amplitudes_.at(i) = (a-b)*amp;
    }
}

void QuantumState::cnot(int control, int target) {
    checkQubit(control);
    checkQubit(target);
    if(target == control) {throw std::invalid_argument("Invalid input, equal indexes");}

    for(size_t i = 0; i < amplitudes_.size(); i++) {
        size_t j = i ^ (std::size_t{1} << target);
        if (j >= i) {continue;}
        if (((i >> control) & 1) == 1) {
            std::complex<double> tmpAmp = amplitudes_.at(i);
            amplitudes_.at(i) = amplitudes_.at(j);
            amplitudes_.at(j) = tmpAmp;
        }
    }
}

void QuantumState::s(int qubit) {
    applyPhase(qubit, std::complex<double>(0.0, 1.0));
}

void QuantumState::t(int qubit) {
    applyPhase(qubit, std::polar(1.0, M_PI / 4));
}

void QuantumState::cz(int control, int target) {
    checkQubit(control);
    checkQubit(target);
    if(target == control) {throw std::invalid_argument("Invalid input, equal indexes");}

    for(size_t i = 0; i < amplitudes_.size(); i++) {
        size_t j = i ^ (std::size_t{1} << target);
        if (j >= i) {continue;}
        if (((i >> control) & 1) == 1) {
            amplitudes_.at(i) *= -1;
        }
    }
}

void QuantumState::phase(int qubit, double theta) {
    applyPhase(qubit, std::polar(1.0,theta));
}