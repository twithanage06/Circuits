#include "components.hpp"
#include <print>

int main(){
    Resistor r1("R1",1,2, 200);
    std::print("Value: {}", r1.get_value());
    return 0;
}