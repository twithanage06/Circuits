#include "components.hpp"
#include "visualise.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_resistor("r1", 0, 1, 100);
    c.add_voltage_source("v1",  1, 2, 100);
    c.add_resistor("r2", 2, 0, 100);
    visualise(c.get_components(), "comp.svg");
    return 0;
}