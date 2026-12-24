#include "QuantumState.h"
#include <cmath>
#include <complex>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

typedef std::complex<double> cd;

static int total = 0;
static int failures = 0;

const double R = 1.0 / std::sqrt(2.0);
const double PI = std::acos(-1.0);
const cd IM(0.0, 1.0);

// Prints PASS or FAIL for one check and keeps a running count.
static void check(bool ok, const std::string& name) {
    total++;
    if (!ok) failures++;
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
}

// True if two complex numbers are equal up to tiny rounding error.
static bool close(cd a, cd b, double tol = 1e-12) {
    return std::abs(a - b) < tol;
}

// True if every amplitude of the state matches the expected list.
static bool stateIs(const QuantumState& s, const std::vector<cd>& expected) {
    const std::vector<cd>& amps = s.getAmplitudes();
    if (amps.size() != expected.size()) return false;
    for (std::size_t i = 0; i < amps.size(); i++) {
        if (!close(amps[i], expected[i])) return false;
    }
    return true;
}

// True if two states have the same amplitudes.
static bool sameState(const QuantumState& a, const QuantumState& b) {
    return stateIs(a, b.getAmplitudes());
}

// True if running the given action throws std::invalid_argument.
static bool throwsInvalid(const std::function<void()>& action) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

// Two qubits with H on both: all four amplitudes are 0.5. Used by the phase and CZ tests.
static QuantumState plusPlus() {
    QuantumState s(2);
    s.h(0);
    s.h(1);
    return s;
}

// A new state starts as |00...0> with total probability 1.
static void testInitialState() {
    QuantumState s(3);
    check(s.getNumQubits() == 3, "initial: reports 3 qubits");
    check(s.getAmplitudes().size() == 8, "initial: 3 qubits have 8 amplitudes");
    check(stateIs(s, {1, 0, 0, 0, 0, 0, 0, 0}), "initial: starts in |000>");
    check(s.isNormalized(), "initial: total probability is 1");
    check(close(s.probability(0), 1.0), "initial: probability of |000> is 1");
}

// The constructor only accepts 1 to 16 qubits.
static void testConstructorLimits() {
    check(throwsInvalid([] { QuantumState s(0); }), "constructor: 0 qubits is rejected");
    check(throwsInvalid([] { QuantumState s(17); }), "constructor: 17 qubits is rejected");
    check(!throwsInvalid([] { QuantumState s(1); }), "constructor: 1 qubit is accepted");
}

// X flips a qubit: |0> becomes |1>, and doing it twice changes nothing.
static void testX() {
    QuantumState a(2);
    a.x(0);
    check(stateIs(a, {0, 1, 0, 0}), "X: qubit 0 turns |00> into |01>");
    QuantumState b(2);
    b.x(1);
    check(stateIs(b, {0, 0, 1, 0}), "X: qubit 1 turns |00> into |10>");
    QuantumState c(2);
    c.x(1);
    c.x(1);
    check(stateIs(c, {1, 0, 0, 0}), "X: applying it twice undoes it");
}

// Y flips a qubit and adds a phase: |0> becomes i|1>, |1> becomes -i|0>.
static void testY() {
    QuantumState a(2);
    a.y(0);
    check(stateIs(a, {0, IM, 0, 0}), "Y: |00> becomes i|01>");
    QuantumState b(2);
    b.x(0);
    b.y(0);
    check(stateIs(b, {-IM, 0, 0, 0}), "Y: |01> becomes -i|00>");
    QuantumState c = plusPlus();
    QuantumState d = plusPlus();
    c.y(1);
    c.y(1);
    check(sameState(c, d), "Y: applying it twice undoes it");
}

// Z leaves |0> alone and flips the sign of |1>.
static void testZ() {
    QuantumState a(2);
    a.z(0);
    check(stateIs(a, {1, 0, 0, 0}), "Z: |00> is unchanged");
    QuantumState b(2);
    b.x(0);
    b.z(0);
    check(stateIs(b, {0, -1, 0, 0}), "Z: |01> gets a minus sign");
    QuantumState c = plusPlus();
    c.z(0);
    check(stateIs(c, {0.5, -0.5, 0.5, -0.5}), "Z: only amplitudes with qubit 0 = 1 flip sign");
}

// H turns |0> into an equal mix, and |1> into an equal mix with a minus sign.
static void testH() {
    QuantumState a(2);
    a.h(0);
    check(stateIs(a, {R, R, 0, 0}), "H: |00> becomes (|00> + |01>)/sqrt2");
    QuantumState b(2);
    b.x(0);
    b.h(0);
    check(stateIs(b, {R, -R, 0, 0}), "H: |01> becomes (|00> - |01>)/sqrt2");
    QuantumState c(2);
    c.h(1);
    check(stateIs(c, {R, 0, R, 0}), "H: qubit 1 mixes |00> and |10>");
    QuantumState d = plusPlus();
    d.h(0);
    d.h(1);
    check(stateIs(d, {1, 0, 0, 0}), "H: applying it twice undoes it");
}

// S, T, and phase only change phases of the |1> part; they must agree with each other.
static void testPhaseGates() {
    QuantumState a = plusPlus();
    a.s(0);
    check(stateIs(a, {0.5, 0.5 * IM, 0.5, 0.5 * IM}), "S: multiplies qubit-0 = 1 amplitudes by i");

    QuantumState b = plusPlus();
    QuantumState c = plusPlus();
    b.s(1);
    b.s(1);
    c.z(1);
    check(sameState(b, c), "S: applying it twice equals Z");

    QuantumState d = plusPlus();
    QuantumState e = plusPlus();
    d.t(0);
    d.t(0);
    e.s(0);
    check(sameState(d, e), "T: applying it twice equals S");

    QuantumState f = plusPlus();
    QuantumState g = plusPlus();
    for (int k = 0; k < 4; k++) f.t(1);
    g.z(1);
    check(sameState(f, g), "T: applying it four times equals Z");

    QuantumState h = plusPlus();
    QuantumState i = plusPlus();
    h.phase(0, PI / 2);
    i.s(0);
    check(sameState(h, i), "phase: an angle of pi/2 equals S");

    QuantumState j = plusPlus();
    j.phase(1, PI / 4);
    check(close(j.getAmplitudes()[2], 0.5 * std::polar(1.0, PI / 4)), "phase: qubit 1 = 1 amplitude gets e^(i*pi/4)");
}

// CNOT flips the target only when the control is 1.
static void testCnot() {
    QuantumState a(2);
    a.x(1);
    a.cnot(1, 0);
    check(stateIs(a, {0, 0, 0, 1}), "CNOT: control 1 flips the target (|10> -> |11>)");
    QuantumState b(2);
    b.x(1);
    b.cnot(0, 1);
    check(stateIs(b, {0, 0, 1, 0}), "CNOT: control 0 leaves the state alone");
    QuantumState c(2);
    c.cnot(0, 1);
    check(stateIs(c, {1, 0, 0, 0}), "CNOT: |00> is unchanged");
    QuantumState d(2);
    QuantumState e(2);
    d.h(0);
    e.h(0);
    d.cnot(0, 1);
    d.cnot(0, 1);
    check(sameState(d, e), "CNOT: applying it twice undoes it");
}

// CZ flips the sign only when both qubits are 1, and it does not care which is the control.
static void testCz() {
    QuantumState a = plusPlus();
    a.cz(0, 1);
    check(stateIs(a, {0.5, 0.5, 0.5, -0.5}), "CZ: only |11> gets a minus sign");
    QuantumState b = plusPlus();
    b.cz(1, 0);
    check(sameState(a, b), "CZ: control and target can be swapped");
    QuantumState c = plusPlus();
    c.h(1);
    c.cnot(0, 1);
    c.h(1);
    check(sameState(a, c), "CZ: equals H, CNOT, H on the target");
}

// Combining gates: H Z H acts like X.
static void testIdentities() {
    QuantumState a(2);
    QuantumState b(2);
    a.h(0);
    a.z(0);
    a.h(0);
    b.x(0);
    check(sameState(a, b), "identity: H Z H equals X");
}

// H then CNOT makes entangled states with only the all-0 and all-1 outcomes.
static void testEntanglement() {
    QuantumState bell(2);
    bell.h(0);
    bell.cnot(0, 1);
    check(stateIs(bell, {R, 0, 0, R}), "Bell state: (|00> + |11>)/sqrt2");

    QuantumState ghz(3);
    ghz.h(0);
    ghz.cnot(0, 1);
    ghz.cnot(1, 2);
    check(stateIs(ghz, {R, 0, 0, 0, 0, 0, 0, R}), "GHZ state: (|000> + |111>)/sqrt2");
}

// Gates never change the total probability.
static void testNormalization() {
    QuantumState s(4);
    for (int q = 0; q < 4; q++) s.h(q);
    s.t(2);
    s.cnot(3, 0);
    s.y(1);
    s.cz(0, 2);
    s.phase(3, 1.234);
    s.s(1);
    s.x(0);
    check(s.isNormalized(), "normalization: stays 1 after a long circuit");
}

// Bad qubit numbers and repeated qubits must be rejected.
static void testInvalidArguments() {
    QuantumState s(2);
    check(throwsInvalid([&] { s.x(-1); }), "errors: negative qubit is rejected");
    check(throwsInvalid([&] { s.x(2); }), "errors: qubit past the end is rejected");
    check(throwsInvalid([&] { s.h(5); }), "errors: H rejects a bad qubit");
    check(throwsInvalid([&] { s.phase(2, 1.0); }), "errors: phase rejects a bad qubit");
    check(throwsInvalid([&] { s.cnot(0, 0); }), "errors: CNOT with the same qubit twice is rejected");
    check(throwsInvalid([&] { s.cnot(0, 2); }), "errors: CNOT rejects a bad target");
    check(throwsInvalid([&] { s.cz(1, 1); }), "errors: CZ with the same qubit twice is rejected");
    check(throwsInvalid([&] { s.measure(2); }), "errors: measure rejects a bad qubit");
}

// Measuring a state that is already definite always gives that answer and changes nothing.
static void testMeasureBasisStates() {
    QuantumState a(2);
    a.x(1);
    check(a.measure() == 2, "measure: |10> always gives outcome 2");
    check(stateIs(a, {0, 0, 1, 0}), "measure: |10> is unchanged afterward");

    QuantumState b(2);
    b.x(1);
    check(b.measure(1) == 1, "measure qubit: qubit 1 of |10> is 1");
    check(b.measure(0) == 0, "measure qubit: qubit 0 of |10> is 0");
    check(stateIs(b, {0, 0, 1, 0}), "measure qubit: |10> is unchanged afterward");
}

// Measuring everything collapses the state to one basis state with amplitude 1.
static void testMeasureCollapse() {
    QuantumState bell(2);
    bell.h(0);
    bell.cnot(0, 1);
    std::size_t r = bell.measure();
    check(r == 0 || r == 3, "measure: Bell state only gives 00 or 11");
    check(close(bell.getAmplitudes()[r], 1.0), "measure: the chosen outcome has amplitude 1 afterward");
    check(bell.isNormalized(), "measure: state is normalized afterward");

    QuantumState one(1);
    one.h(0);
    std::size_t m = one.measure(0);
    std::vector<cd> expected = {0, 0};
    expected[m] = 1;
    check(stateIs(one, expected), "measure qubit: |+> collapses to |0> or |1> with amplitude 1");

    QuantumState two = plusPlus();
    std::size_t k = two.measure(0);
    std::vector<cd> expectedTwo(4, 0.0);
    for (std::size_t i = 0; i < 4; i++) {
        if ((i & 1) == k) expectedTwo[i] = R;
    }
    check(stateIs(two, expectedTwo), "measure qubit: the other qubit stays in superposition, rescaled to 1/sqrt2");
    check(two.isNormalized(), "measure qubit: state is normalized afterward");
}

// Sampling reads out many results without changing the state.
static void testSampleBasics() {
    QuantumState bell(2);
    bell.h(0);
    bell.cnot(0, 1);
    QuantumState reference(2);
    reference.h(0);
    reference.cnot(0, 1);
    std::vector<std::size_t> counts = bell.sample(1000);
    check(sameState(bell, reference), "sample: the state is unchanged afterward");
    std::size_t sum = 0;
    for (std::size_t c : counts) sum += c;
    check(sum == 1000, "sample: the counts add up to the number of shots");
    check(counts.size() == 4, "sample: one count per basis state");

    QuantumState zero(2);
    std::vector<std::size_t> allZero = zero.sample(500);
    check(allZero[0] == 500, "sample: |00> is always measured as 00");
}

// Sampling a Bell state: never 01 or 10, and about half 00, half 11.
// Allowed error is 250 of 10000 shots (5 standard deviations), so a correct simulator essentially never fails by chance.
static void testSampleBell() {
    QuantumState bell(2);
    bell.h(0);
    bell.cnot(0, 1);
    std::vector<std::size_t> counts = bell.sample(10000);
    check(counts[1] == 0 && counts[2] == 0, "sample: Bell state never gives 01 or 10");
    check(std::abs((double)counts[0] - 5000.0) < 250.0, "sample: Bell state gives 00 about half the time");
    check(std::abs((double)counts[3] - 5000.0) < 250.0, "sample: Bell state gives 11 about half the time");
}

// Three qubits with H on each: all 8 outcomes should be about equally likely (80000 shots, 10000 each, allowed error 500).
static void testSampleUniform() {
    QuantumState s(3);
    for (int q = 0; q < 3; q++) s.h(q);
    std::vector<std::size_t> counts = s.sample(80000);
    bool allClose = true;
    for (std::size_t c : counts) {
        if (std::abs((double)c - 10000.0) > 500.0) allClose = false;
    }
    check(allClose, "sample: three H gates give 8 roughly equal outcomes");
}

// Measuring everything on fresh Bell states, many times: only 00 or 11, about half each.
static void testMeasureStatistics() {
    int zeros = 0;
    int threes = 0;
    int other = 0;
    for (int trial = 0; trial < 10000; trial++) {
        QuantumState bell(2);
        bell.h(0);
        bell.cnot(0, 1);
        std::size_t r = bell.measure();
        if (r == 0) zeros++;
        else if (r == 3) threes++;
        else other++;
    }
    check(other == 0, "measure: Bell state never gives 01 or 10 over 10000 trials");
    check(std::abs(zeros - 5000) < 250, "measure: Bell state gives 00 about half the time");

    int ones = 0;
    for (int trial = 0; trial < 10000; trial++) {
        QuantumState s(1);
        s.h(0);
        if (s.measure(0) == 1) ones++;
    }
    check(std::abs(ones - 5000) < 250, "measure qubit: |+> gives 1 about half the time");
}

// In a Bell state the two qubits always agree: measuring one tells you the other.
static void testBellCorrelation() {
    bool allAgree = true;
    for (int trial = 0; trial < 1000; trial++) {
        QuantumState bell(2);
        bell.h(0);
        bell.cnot(0, 1);
        std::size_t first = bell.measure(0);
        std::size_t second = bell.measure(1);
        if (first != second) allAgree = false;
    }
    check(allAgree, "correlation: measuring qubit 0 then qubit 1 of a Bell state always agrees");
}

int main() {
    testInitialState();
    testConstructorLimits();
    testX();
    testY();
    testZ();
    testH();
    testPhaseGates();
    testCnot();
    testCz();
    testIdentities();
    testEntanglement();
    testNormalization();
    testInvalidArguments();
    testMeasureBasisStates();
    testMeasureCollapse();
    testSampleBasics();
    testSampleBell();
    testSampleUniform();
    testMeasureStatistics();
    testBellCorrelation();

    std::cout << "\n" << (total - failures) << " of " << total << " checks passed\n";
    return failures == 0 ? 0 : 1;
}