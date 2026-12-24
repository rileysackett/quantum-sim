#include "QuantumState.h"

int main() {
    QuantumState q(2);
    q.h(0);
    q.cnot(0,1);
    std::vector<std::size_t> results = q.sample(10000);
    for(std::size_t i = 0; i < results.size(); i++) {
        std::cout << results.at(i) << std::endl;
    }
    return 0;
}