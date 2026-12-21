#include "components.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1", 1, 2, 1000);
    c.add_capacitor("C1", 2, 0, 1e-6);
    c.transient(0.005, 1e-6);
    double ans = c.get_current("C1", 1e-3);
    std::print("{}\n",ans);
    return 0;
}