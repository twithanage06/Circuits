#include "components.hpp"
#include <stdexcept>
#include <cmath>
#include <utility>

double Component::across(const std::vector<double>& V) const{
    double v1;
    double v2;
    if (n1 == 0){
        v1 = 0;
    } 
    else{
        v1 = V[n1 - 1];
    }
    if (n2 == 0){
        v2 = 0;
    } 
    else{
        v2 = V[n2 - 1];
    }
    return v1 - v2;
}

int VoltageSource::get_row() const{
    return row; 
}
const std::string& Component::get_name() const{
    return name;
}

const std::pair<int, int> Component::get_nodes(){
    return {n1, n2};
}

double CurrentSource::get_value() const{
    return A;
}

double CurrentSource::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    return A;
}

double Resistor::get_value() const{
    return R;
}

double Resistor::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    return across(V)/R;
}

double Capacitor::get_value() const{
    return C;
}

char VoltageSource::type() const{
    return 'V';
}  

char CurrentSource::type() const{
    return 'I';
}  

char Resistor::type() const{
    return 'R';
}   

char Capacitor::type() const{
    return 'C';
}  

char Inductor::type() const{
    return 'L';
}  

double Capacitor::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    if (!transient){
        return 0;
    }
    double dV = across(V) - across(V_prev);
    return C*(dV/dt);
}

double Inductor::current(const std::vector<double>& V, const std::vector<double>& /*V_prev*/) const {
    return V[get_row()];
}

double Inductor::get_value() const{
    return L;
}


double VoltageSource::get_value() const{
    return E;
}

double VoltageSource::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    return -V[row]; //The source technically absorbs the current so it'll come out as negative, the - sign just makes it more readable
}

void Resistor::stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const{
    /*
    Adds the conductance of the resistor to the larger conductance matrix to create a KCL equation for the respective nodes
    Inputs:
        G - Conductance matrix
        I - Current matrix
    */
    double g = 1/R; //Calc conductance
    //node to zeroth indexed matrix position conversion
    int k1 = n1-1; 
    int k2 = n2-1;

    if (n1){ //if either node is connected to ground it is zero so skip it
        G[k1][k1] += g; //This node's conductance
    }
    if (n2){
        G[k2][k2] += g;
    }
    if (n1 && n2){
        G[k1][k2] -= g; //how n2's voltage affects n1's current
        G[k2][k1] -= g; //vice versa
    }
}

void Capacitor::stamp(std::vector<std::vector<double>> &G, std::vector<double> &I) const{
    //For DC components, capacitors are an open wire
    if (transient == false){
        return;
    }
    if (dt <= 0){
        throw std::runtime_error("Capacitor " + name + ": dt not set");
    }
    double g = C/dt;
    int k1 = n1-1; 
    int k2 = n2-1;
    if (n1){ //if either node is connected to ground it is zero so skip it
        G[k1][k1] += g; //This node's conductance
        I[k1] += g * v_prev;
    }
    if (n2){
        G[k2][k2] += g;
        I[k2] -= g * v_prev;
    }
    if (n1 && n2){
        G[k1][k2] -= g; //how n2's voltage affects n1's current
        G[k2][k1] -= g; //vice versa
    }

}

void Inductor::stamp(std::vector<std::vector<double>> &G, std::vector<double> &I) const{
    VoltageSource::stamp(G, I);
    //For DC components, inductors are a short circuit
    if (transient == false){
        return;
    }
    if (dt <= 0){
        throw std::runtime_error("Inductor " + name + ": dt not set");
    }
    double r = L / dt;            
    int row = get_row();
    G[row][row] -= r;             
    I[row] -= r * i_prev;

}

void CurrentSource::stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const{
    /*
    Add the current in this source to the current matrix
    Inputs:
        G - Conductance matrix
        I - Current matrix
    */
    int k1 = n1-1;
    int k2 = n2-1;
    if (n1){
        I[k1] += -A; //The current source pulls current out of node 1
    }
    if (n2){
        I[k2] += A; //To give it to node 2
    }
}

void VoltageSource::stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const{
    int k1 = n1 - 1;
    int k2 = n2 - 1;

    if (n1){
        G[k1][row] += 1;   
        G[row][k1] += 1; 
    }
    if (n2){
        G[k2][row] -= 1;   
        G[row][k2] -= 1; 
    }
    I[row] += E;
}

void VoltageSource::row_setter(int r){
    row = r;
}

void Circuit::add_resistor(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    //Add a resistor to the components vector
    components.push_back(std::make_unique<Resistor>(name,n1,n2,value));
    
}

void Circuit::add_current_source(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    //Add a resistor to the components vector
    components.push_back(std::make_unique<CurrentSource>(name,n1,n2,value));
}

void Circuit::add_capacitor(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    //Add a resistor to the components vector
    auto cap = std::make_unique<Capacitor>(name, n1, n2, value);
    capacitors.push_back(cap.get());
    components.push_back(std::move(cap));    
}

void Circuit::add_voltage_source(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    auto vs = std::make_unique<VoltageSource>(name, n1, n2, value);
    vsources.push_back(vs.get());
    components.push_back(std::move(vs));    
}

void Circuit::add_inductor(const std::string &name, int n1, int n2, double value){
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    auto i = std::make_unique<Inductor>(name, n1, n2, value);
    vsources.push_back(i.get());
    inductors.push_back(i.get());
    components.push_back(std::move(i));    
}

void Circuit::build_matrix(){
    size = nodes + vsources.size();

    //Initialise the size for each matrix to start building the values in the circuit
    I.assign(size,0);
    G.assign(size, std::vector<double> (size,0));
    V.assign(size, 0.0);

    
    for (int k=0; k<vsources.size(); k++){
        vsources[k]->row_setter(nodes + k);
    }
    //Iterate through the components and stamp each value
    for (int i=0; i<components.size(); i++){
        components[i]->stamp(G,I);
    }
}

void Circuit::solve(){
    /*
    Solve for the unknown voltages using Gaussian's elimination
    */
    //First zero everything below the diagonal
    for (int p = 0; p < size; p++) { //The pivot row 
        int best = p;
        for (int r = best+1; r < size; r++) {
            if (std::abs(G[r][p]) > std::abs(G[best][p])) {
                best = r;
            }
        }
        if (std::abs(G[best][p]) < 1e-12) {
            throw std::runtime_error("Singular matrix: check for floating nodes or missing ground");
        }
        std::swap(G[p], G[best]);
        std::swap(I[p], I[best]);
        for (int r = p+1; r < size; r++) { //The rows below the pivot   
            double m = G[r][p] / G[p][p]; //The factor in which the columns need to be multiplied by to make the cell 0
            for (int c = p; c < size; c++) {  //Subtract the pivot cell multiplied the factor from the current cell
                G[r][c] -= m*G[p][c];
            }
            I[r] -= m*I[p]; //Reflect the changes to current
        }
    }

    //Now solve the triangle backwards since the node would have been calculated
    for (int i = size - 1; i>=0; i--) {
        double sum = I[i];
        for (int j = i+1; j < size; j++) {
            sum -= (G[i][j]*V[j]);
        }
        V[i] = sum/G[i][i];
    }
}

double Circuit::get_voltage(const std::string& name){
    double v1;
    double v2;
    std::string current_name = "";
    int pos = 0;
    while (current_name != name &&  pos < components.size()){ //Find the position of the name
        pos++;
        current_name = components[pos-1]->get_name();
    }
    if (current_name != name){
        throw std::runtime_error("No component named " + name);
    }
    //Get the nodes the componeent is connected to
    auto [n1, n2] = components[pos-1]->get_nodes();
    if (n1 == 0){
        v1 = 0;
    } 
    else{
        v1 = V[n1 - 1];
    }
    if (n2 == 0){
        v2 = 0;
    } 
    else{
        v2 = V[n2 - 1];
    }
    return v1 - v2;
    
}

double Circuit::get_current(const std::string& name){
    double c1;
    double c2;
    std::string current_name = "";
    int pos = 0;
    while (current_name != name &&  pos < components.size()){ //Find the position of the name
        pos++;
        current_name = components[pos-1]->get_name();
    }
    if (current_name != name){
        throw std::runtime_error("No component named " + name);
    }
    return components[pos-1]->current(V, V);
}

double Circuit::get_current(const std::string& name, double t){
    int idx = std::lround(t/dt);
    if (idx >= history.size()){
        throw std::runtime_error("Requested time out of recorded history range");
    }
    double c1;
    double c2;
    std::string current_name = "";
    int pos = 0;
    while (current_name != name &&  pos < components.size()){ //Find the position of the name
        pos++;
        current_name = components[pos-1]->get_name();
    }
    if (current_name != name){
        throw std::runtime_error("No component named " + name);
    }
    const std::vector<double>& now = history[idx];
    std::vector<double> prev;
    if (idx == 0) {
        prev.assign(now.size(), 0.0);   
    }
    else {
        prev = history[idx - 1];
    }

    return components[pos-1]->current(now, prev);
}

void Capacitor::set_dt(double set_dt){
    dt = set_dt;
}
void Capacitor::set_v_prev(double set_v_prev){
    v_prev = set_v_prev;
}
void Capacitor::set_transience(bool flag){
    transient = flag;
}

void Inductor::set_dt(double set_dt){
    dt = set_dt;
}
void Inductor::set_i_prev(double set_i_prev){
    i_prev = set_i_prev;
}
void Inductor::set_transience(bool flag){
    transient = flag;
}

void Circuit::transient(double t_end, double dt){
    this->dt = dt;
    for (int i = 0; i < capacitors.size(); i++) {
        Capacitor* cap = capacitors[i];
        cap->set_transience(true);
        cap->set_dt(dt);
    }
    for (int i = 0; i < inductors.size(); i++) {
        Inductor* ind = inductors[i];
        ind->set_transience(true);
        ind->set_dt(dt);
    }
    times.clear();
    history.clear();

    times.push_back(0.0);
    history.push_back(std::vector<double>(nodes + vsources.size(), 0.0));

    for (double t = dt; t <= t_end; t += dt){
        build_matrix();
        solve();
        times.push_back(t);
        history.push_back(V);


        for (auto* cap : capacitors) {
            cap->set_v_prev(cap->across(V));
        }
        for (auto* ind : inductors) {
            ind->set_i_prev(V[ind->get_row()]);
        }
    }
}

const std::vector<std::unique_ptr<Component>>& Circuit::get_components() const {
    return components;
}