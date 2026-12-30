#include "components.hpp"
#include "visualise.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1", 1, 2, 100);
    c.add_resistor("R2", 2, 3, 100);
    c.add_resistor("R3", 3, 0, 100);
    c.add_resistor("R4", 2, 0, 100);   // R4 is in parallel with (R2 + R3)
    visualise(c.get_components());
    return 0;
}