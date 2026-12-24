#include "QuantumState.h"

QuantumState::QuantumState(int num_qubits) {
    if((num_qubits > 16) || (num_qubits < 1)) {throw std::invalid_argument("Invalid number of qubits. Acceptable range: 1-16");}
    num_qubits_ = num_qubits;
    amplitudes_.assign(std::size_t{1} << num_qubits_, 0.0);
    amplitudes_[0] = 1.0;
    rng_.seed(std::random_device{}());
}

int QuantumState::getNumQubits() const {
    return num_qubits_;
}

const std::vector<std::complex<double>>& QuantumState::getAmplitudes() const {
    return amplitudes_;
}

void QuantumState::setAmplitude(int index, std::complex<double> amplitude) {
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
//checks that all probabilities of state sum to 1. tolerance for floating point error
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
//error check to ensure qubit being acted on actually exists
void QuantumState::checkQubit(int qubit) {
    if((qubit < 0) || (qubit >= num_qubits_)) {throw std::invalid_argument("Invalid qubit index");}
}
//applies phase shift to chosen qubit using complex input
void QuantumState::applyPhase(int qubit, std::complex<double> phase) {
    checkQubit(qubit);
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        if (((i >> qubit) & 1) == 1) {
            amplitudes_.at(i) *= phase;
        }
    }
}
//pauli x gate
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
//pauli y gate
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
//pauli z gate
void QuantumState::z(int qubit) {
    applyPhase(qubit, -1.0);
}
//hadamard gate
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
//controlled not gate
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
//s gate
void QuantumState::s(int qubit) {
    applyPhase(qubit, std::complex<double>(0.0, 1.0));
}
//t gate
void QuantumState::t(int qubit) {
    applyPhase(qubit, std::polar(1.0, M_PI / 4));
}
//controlled z gate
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

//generic phase shift using polar complex num
void QuantumState::phase(int qubit, double theta) {
    applyPhase(qubit, std::polar(1.0,theta));
}
//generates double between [0,1]
double QuantumState::randomUnit() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng_);
}

//measure whole state
std::size_t QuantumState::measure() {
    double d = randomUnit();
    double sum = 0;
    std::size_t outcome = amplitudes_.size() - 1;
    for(std::size_t i = 0; i < amplitudes_.size(); i++) {
        sum += probability(i);
        if (sum > d) {outcome = i; break;}
    }
    amplitudes_.at(outcome) = 1;
    for(std::size_t j = 0; j < amplitudes_.size(); j++) {
        if(j == outcome) {continue;}
            amplitudes_.at(j) = 0;
    }
    return outcome;
}

//measure specific qubit
std::size_t QuantumState::measure(int qubit) {
    checkQubit(qubit);
    double d = randomUnit();
    double p1 = 0;
    std::size_t outcome = 0;
    double p;
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        if (((i >> qubit) & 1) == 1) {p1 += probability(i);}
    }
    p = 1 - p1;
    if (d < p1) {outcome = 1; p = p1;}
    for(size_t i = 0; i < amplitudes_.size(); i++) {
        if (((i >> qubit) & 1) == outcome) {
            amplitudes_.at(i) /= std::sqrt(p);
        } else {
            amplitudes_.at(i) = 0;
        }
    }
    return outcome;
}

//input number of measurement iterations. 
//a vector will be returned with the the number of times that a given index of amplitudes_ was measured at its respective index.
std::vector<std::size_t> QuantumState::sample(std::size_t iterations) {
    std::vector<double> cumulative(amplitudes_.size());
    double sum = 0;
    for(std::size_t i = 0; i < amplitudes_.size(); i++) {
        sum += probability(i);
        cumulative.at(i) = sum;
    }
    std::vector<std::size_t> counts(amplitudes_.size(), 0);
    for(std::size_t k = 0; k < iterations; k++) {
        double d = randomUnit();
        std::size_t outcome = std::upper_bound(cumulative.begin(), cumulative.end(), d) - cumulative.begin();
        if (outcome >= amplitudes_.size()) {outcome = amplitudes_.size() - 1;}
        counts.at(outcome)++;
    }
    return counts;
}