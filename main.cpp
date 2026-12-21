#include "components.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 5);
    c.add_resistor("R1",1,2,1000);
    c.add_resistor("R2", 2, 3, 1000);
    c.add_inductor("L1",3,0,1000);
    c.build_matrix();
    c.solve();
    double ans = c.get_voltage("R2");
    std::print("{}\n",ans);
    return 0;
}