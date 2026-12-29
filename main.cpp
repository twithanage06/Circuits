#include "components.hpp"
#include "visualise.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_voltage_source("Vs", 0, 1, 5);
    c.add_resistor("R1", 1, 2, 1000);
    c.add_capacitor("C1", 2, 3, 10);
    c.add_inductor("L1", 3, 4, 1);
    c.add_current_source("Is", 4, 5, 10);
    c.add_voltage_source("V2", 5, 0, 1);
    visualise(c.get_components());
    return 0;
}