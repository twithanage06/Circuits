#include "components.hpp"
#include <stdexcept>


double Resistor::get_value(){
    return R;
}

double Capacitor::get_value(){
    return C;
}

double Inductor::get_value(){
    return L;
}

void Resistor::stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const{
    double g = 1/R;
    int k1 = n1-1;
    int k2 = n2-1;
    if (n1){
        G[k1][k1] += g;
    }
    if (n2){
        G[k2][k2] += g;
    }
    if (n1 && n2){
        G[k1][k2] -= g;
        G[k2][k1] -= g;
    }
}

void CurrentSource::stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const{
    int k1 = n1-1;
    int k2 = n2-1;
    if (n1){
        I[k1] += -A;
    }
    if (n2){
        I[k2] += A;
    }

}


void Circuit::add_resistor(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    nodes = std::max({nodes, n1, n2});
    components.push_back(std::make_unique<Resistor>(name,n1,n2,value));
    
}

void Circuit::add_current_source(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    nodes = std::max({nodes, n1, n2});
    components.push_back(std::make_unique<CurrentSource>(name,n1,n2,value));
}

void Circuit::build_matrix(){
    I.assign(nodes,0);
    G.assign(nodes, std::vector<double> (nodes,0));
}