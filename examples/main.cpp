#include "components.hpp"
#include "visualise.hpp"
#include <iostream>

int main(){
    //RLC circuit
    Circuit c_rlc;
    c_rlc.add_voltage_source("v1",  0, 1, 100);
    c_rlc.add_resistor("R1", 1, 2, 100);
    c_rlc.add_inductor("L1", 2, 3, 100);
    c_rlc.add_capacitor("C1", 3, 0, 100);
    c_rlc.solve();
    double c_r1_rlc = c_rlc.get_current("R1");
    std::cout<<c_r1_rlc<<std::endl;

    //transient circuit
    Circuit c_t;
    c_t.add_voltage_source("v1",  0, 1, 100);
    c_t.add_resistor("R1", 1, 2, 100);
    c_t.add_inductor("L1", 2, 3, 100);
    c_t.add_capacitor("C1", 3, 0, 100);
    c_t.solve();
    c_t.transient(0.005, 1e-5);
    double c_r1_t = c_rlc.get_current("C1");
    std::cout<<c_r1_t<<std::endl;

    //Voltage Divider
    Circuit c_vd;
    c_vd.add_voltage_source("V1", 1, 0, 5);
    c_vd.add_resistor("R1", 1, 2, 1000);
    c_vd.add_resistor("R2", 2, 0, 1000);
    visualise(c_vd.get_components(), "voltage_divider.svg");

    //Parallel branching
    Circuit c_pb;
    c_pb.add_voltage_source("V1", 1, 0, 5);
    c_pb.add_resistor("R1", 1, 2, 1000);
    c_pb.add_resistor("R2", 1, 2, 1000);
    c_pb.add_capacitor("C1", 2, 0, 100);
    c_pb.add_inductor("L1", 2, 0, 100);
    visualise(c_pb.get_components(), "parallel_branching.svg");
    return 0;
}