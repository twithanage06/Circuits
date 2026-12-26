#include "components.hpp"
#include "visualise.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1", 1, 2, 1000);
    c.add_inductor("L1", 2, 0, 1);
    c.transient(0.005, 1e-5);
    double ans =  c.get_current("L1", 1e-3);
    std::print("{}\n",ans);
    return 0;
}