#include "QuantumState.h"

int main() {
    // QuantumState state1(2);
    // std::cout << state1.getNumQubits() << std::endl;
    // std::cout << state1.getAmplitudes().size() << std::endl;
    // state1.printState();
    // state1.x(0);
    // state1.y(0);
    // state1.printState();

    QuantumState state2(2);
    std::cout << state2.getNumQubits() << std::endl;
    std::cout << state2.getAmplitudes().size() << std::endl;
    state2.printState();
    state2.h(0);
    state2.printState();
    state2.cnot(0,1);
    state2.printState();
    return 0;
}