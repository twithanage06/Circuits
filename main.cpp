#include "components.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_voltage_source("V1", 1, 0, 9);
    c.add_resistor("R1",1,2,2000);
    c.add_resistor("R2", 2, 0, 2000);
    c.build_matrix();
    c.solve();
    double ans = c.get_voltage("R2");
    std::print("{}\n",ans);
    return 0;
}