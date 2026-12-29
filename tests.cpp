#include "components.hpp"
#include "components.hpp"
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>

static int passed = 0, failed = 0;

static void check_close(const std::string& what, double got, double expected, double tol = 1e-9) {
    if (std::abs(got - expected) <= tol) passed++;
    else { failed++; std::printf("FAIL: %s\n  got %.12g, expected %.12g\n", what.c_str(), got, expected); }
}

template <typename Fn>
static void check_throws(const std::string& what, Fn fn) {
    try { fn(); failed++; std::printf("FAIL: %s (no exception)\n", what.c_str()); }
    catch (const std::exception&) { passed++; }
}

static void test_voltage_divider() {
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1", 1, 2, 1000);
    c.add_resistor("R2", 2, 0, 1000);
    c.build_matrix(); c.solve();
    check_close("divider: V(R2)", c.get_voltage("R2"), 2.5);
    check_close("divider: I(R1)", c.get_current("R1"), 0.0025);
    check_close("divider: I(R2)", c.get_current("R2"), 0.0025);
    check_close("divider: I(V1)", c.get_current("V1"), 0.0025);
}

static void test_current_source() {
    Circuit c;
    c.add_current_source("I1", 0, 1, 3);
    c.add_resistor("R1", 1, 0, 200);
    c.build_matrix(); c.solve();
    check_close("current source: V(R1)", c.get_voltage("R1"), 600);
}

static void test_three_node_ladder() {
    Circuit c;
    c.add_current_source("I1", 0, 1, 1);
    c.add_resistor("Ra", 1, 0, 1);
    c.add_resistor("Rb", 1, 2, 1);
    c.add_resistor("Rc", 2, 3, 1);
    c.add_resistor("Rd", 3, 0, 1);
    c.build_matrix(); c.solve();
    check_close("ladder: V(Ra)", c.get_voltage("Ra"), 0.75);
    check_close("ladder: V(Rb)", c.get_voltage("Rb"), 0.25);
    check_close("ladder: V(Rd)", c.get_voltage("Rd"), 0.25);
}

static void test_capacitor_dc() {
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1", 1, 2, 1000);
    c.add_capacitor("C1", 2, 0, 1e-6);
    c.build_matrix(); c.solve();
    check_close("cap DC: V(C1)", c.get_voltage("C1"), 5);
    check_close("cap DC: I(R1)", c.get_current("R1"), 0);
}

static void test_inductor_dc() {
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1", 1, 2, 1000);
    c.add_resistor("R2", 2, 3, 1000);
    c.add_inductor("L1", 3, 0, 1);
    c.build_matrix(); c.solve();
    check_close("ind DC: V(R2)", c.get_voltage("R2"), 2.5);
    check_close("ind DC: I(L1)", c.get_current("L1"), 0.0025);
}

static void test_rc_charging() {
    const double E = 5, R = 1000, C = 1e-6, dt = 1e-5;
    Circuit c;
    c.add_voltage_source("V1", 1, 0, E);
    c.add_resistor("R1", 1, 2, R);
    c.add_capacitor("C1", 2, 0, C);
    c.transient(0.005, dt);
    double a = (R*C/dt) / (R*C/dt + 1);
    double expected = (E/R) * std::pow(a, 100);       // t = 1 ms
    check_close("RC: I(C1) at 1ms", c.get_current("C1", 1e-3), expected);
    check_close("RC: near analytic", c.get_current("C1", 1e-3), (E/R)*std::exp(-1.0), 2e-5);
}

static void test_rl_rising() {
    const double E = 5, R = 1000, L = 1, dt = 1e-5;
    Circuit c;
    c.add_voltage_source("V1", 1, 0, E);
    c.add_resistor("R1", 1, 2, R);
    c.add_inductor("L1", 2, 0, L);
    c.transient(0.005, dt);
    double a = (L/(R*dt)) / (L/(R*dt) + 1);
    double expected = (E/R) * (1 - std::pow(a, 100));  // t = 1 ms
    check_close("RL: I(L1) at 1ms", c.get_current("L1", 1e-3), expected);
    check_close("RL: near analytic", c.get_current("L1", 1e-3), (E/R)*(1 - std::exp(-1.0)), 2e-5);
}

static void test_errors() {
    check_throws("negative node", [] { Circuit c; c.add_resistor("R1", -1, 0, 100); });
    check_throws("unknown name", [] {
        Circuit c; c.add_voltage_source("V1", 1, 0, 5); c.add_resistor("R1", 1, 0, 100);
        c.build_matrix(); c.solve(); c.get_voltage("R9");
    });
    check_throws("floating circuit", [] {
        Circuit c; c.add_resistor("R1", 2, 3, 200); c.add_current_source("I1", 1, 2, 3);
        c.build_matrix(); c.solve();
    });
}

int main() {
    test_voltage_divider();
    test_current_source();
    test_three_node_ladder();
    test_capacitor_dc();
    test_inductor_dc();
    test_rc_charging();
    test_rl_rising();
    test_errors();
    std::printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}