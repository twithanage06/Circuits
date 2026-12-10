#include "components.hpp"
#include <print>

int main(){
    Circuit c;
    c.add_current_source("I1", 0, 1, 3);
    c.add_resistor("R1",1,2,200);
    c.add_resistor("R2", 2, 0, 1000);
    c.build_matrix();
    c.solve();
    double ans = c.get_voltage("R2");
    std::print("{}\n",ans);
    return 0;
}