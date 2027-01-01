#include "components.hpp"
#include "visualise.hpp"
#include <iostream>

int main(){
    Circuit c;
    c.add_voltage_source("v1",  0, 1, 100);
    c.add_resistor("r1", 1, 2, 100);
    c.add_inductor("L1", 2, 0, 100);
    c.solve();
    double c_r1 = c.get_current("r1");
    std::cout<<c_r1<<std::endl;
    return 0;
}