#include "QuantumState.h"

int main() {
    QuantumState state1(2);
    std::cout << state1.getNumQubits() << std::endl;
    std::cout << state1.getAmplitudes().size() << std::endl;
    state1.printState();
    state1.x(1);
    state1.printState();
    state1.x(1);
    state1.printState();
    return 0;
}