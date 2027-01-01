//components.cpp
//Handles the addage and calculation of components

#include "components.hpp"
#include <stdexcept>
#include <cmath>
#include <string>
#include <utility>

const std::pair<std::string, std::string> split(const std::string& phrase, char obj){
    /*
    Splits a string into two at a user chosen character
    Inputs:
        phrase - the phrase to be split
        obj - the character the phrase will be split by
    Outputs:
        left - The left hand side of the phrase (before obj)
        right - the right hand side of the phrase (after obj)
    */
    bool found = false;
    std::string left;
    std::string right;
    for (const auto& c: phrase){
        if (found){
            right += c; //start building right if found
        }
        else{
            if (c == obj){
                found = true;
            }
            else{
                left += c; //build left if not found
            }
        }
    }
    return {left, right};
}

const Component* Circuit::find(const std::string& name) const{
    /*
    Finds a component's details by their name
    Inputs:
        name - name of the component wanting to be found
    Outputs:
        Details of the component
    */
    std::string current_name = "";
    int pos = 0;
    while (current_name != name &&  pos < components.size()){ //Find the position of the name
        pos++;
        current_name = components[pos-1]->get_name();
    }
    if (current_name != name){
        throw std::runtime_error("No component named " + name);
    }
    return components[pos-1].get();
}

double Component::across(const std::vector<double>& V) const{
    /*
    Calculates the voltage between two nodes
    Inputs:
        V - the voltages at every node
    Outpus:
        Voltage between the two nodes
    */
    double v1;
    double v2;
    if (n1 == 0){ //If it's connected to ground
        v1 = 0;
    } 
    else{
        v1 = V[n1 - 1]; //nodes aren't zero indexed, arrays are
    }
    if (n2 == 0){ 
        v2 = 0;
    } 
    else{
        v2 = V[n2 - 1];
    }
    return v1 - v2;
}

//Getters
int VoltageSource::get_row() const{
    return row; 
}
const std::string& Component::get_name() const{
    return name;
}

const std::pair<int, int> Component::get_nodes() const{
    return {n1, n2};
}

double CurrentSource::get_value() const{
    return A;
}

double Resistor::get_value() const{
    return R;
}

double Capacitor::get_value() const{
    return C;
}

double VoltageSource::get_value() const{
    return E;
}

double Inductor::get_value() const{
    return L;
}

const std::vector<double>& Circuit::get_times() const{
    return times;
}

const std::vector<std::unique_ptr<Component>>& Circuit::get_components() const {
    return components;
}

int Circuit::get_node_amt(){
    return nodes+1;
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

void VoltageSource::row_setter(int r){
    row = r;
}

void Circuit::check_name(const std::string& name) const{
    for (const auto& comp : components){
        if (comp->get_name() == name){
            throw std::runtime_error("A component named " + name + " already exists");
        }
    }
}

//Currrents
//positive = current flowing from n1 to n2 through the source
double CurrentSource::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    return A;
}

double Resistor::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    return across(V)/R; //ohms law
}

double Capacitor::current(const std::vector<double>& V, const std::vector<double>& V_prev) const{
    if (dt <=0){ //in DC a capacitor acts as an open circuit so no current goes through it or transient hasn't been run yet
        return 0;
    }
    double dV = across(V) - across(V_prev);
    return C*(dV/dt);
}

double Inductor::current(const std::vector<double>& V, const std::vector<double>& /*V_prev*/) const {
    return V[get_row()]; //inducttor currents exist after nodes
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
    /*
    Adds the conductance of the capacitor to the larger conductance matrix to create a KCL equation for the respective nodes
        G - Conductance matrix
        I - Current matrix
    */
    if (transient == false){//for DC components, capacitors are an open wire
        return;
    }
    if (dt <= 0){
        throw std::runtime_error("Capacitor " + name + ": dt not set");
    }
    double g = C/dt; //conductance of current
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
    /*
    Adds the conductance of the inductor to the larger conductance matrix to create a KCL equation for the respective nodes
        G - Conductance matrix
        I - Current matrix
    */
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
    G[row][row] -= r;  //coefficient of the inductor's own current in its row           
    I[row] -= r * i_prev; //right-hand side: remembers last step's current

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
    /*
    Add the voltage in this source to the current matrix
    Inputs:
        G - Conductance matrix
        I - Current matrix
    */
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

void Circuit::add_resistor(const std::string &name, int n1, int n2, double value){
    /*
    Adds a resistor to the components
    Inputs:
        name - name of the resistor
        n1 - first node
        n2 - second node
        value - value of the resisitor
    */
    check_name(name);
    if (value <= 0){
        throw std::runtime_error("Resistance must be positive");
    }
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    //Add a resistor to the components vector
    components.push_back(std::make_unique<Resistor>(name,n1,n2,value));
}

void Circuit::add_current_source(const std::string &name, int n_from, int n_to, double value){
    /*
    Adds a current source to the components
    Inputs:
        name - name of the current source
        n1 - first node
        n2 - second node
        value - value of the current source
    */
    check_name(name);
    if (n_from < 0 || n_to < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n_from, n_to});
    //Add a resistor to the components vector
    components.push_back(std::make_unique<CurrentSource>(name,n_from,n_to,value));
}

void Circuit::add_capacitor(const std::string &name, int n1, int n2, double value){
    /*
    Adds a capacitor to the components
    Inputs:
        name - name of the capacitor
        n1 - first node
        n2 - second node
        value - value of the capacitor
    */
    check_name(name);
    if (value <= 0){
        throw std::runtime_error("Capacitance must be positive");
    }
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

void Circuit::add_voltage_source(const std::string &name, int n_plus, int n_minus, double value){
    /*
    Adds a voltage source to the components
    Inputs:
        name - name of the voltage source
        n1 - first node
        n2 - second node
        value - value of the voltage source
    */
    check_name(name);
    if (n_plus < 0 || n_minus < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n_plus, n_minus});
    auto vs = std::make_unique<VoltageSource>(name, n_plus, n_minus, value);
    vsources.push_back(vs.get()); //add it to its own sources list
    components.push_back(std::move(vs));    
}

void Circuit::add_inductor(const std::string &name, int n1, int n2, double value){
    /*
    Adds an inductor to the components
    Inputs:
        name - name of the inductor
        n1 - first node
        n2 - second node
        value - value of the inductor
    */
    check_name(name);
    if (value <= 0){
        throw std::runtime_error("Inductance must be positive");
    }
    if (n1 < 0 || n2 < 0){
        throw std::runtime_error("Node numbers can't be negative");
    }
    //Update the max number of nodes
    nodes = std::max({nodes, n1, n2});
    auto i = std::make_unique<Inductor>(name, n1, n2, value);
    vsources.push_back(i.get()); //inductors inherit from voltage sources
    inductors.push_back(i.get()); //inductors will also require their own list
    components.push_back(std::move(i));    
}

void Circuit::build_matrix(){
    /*
    Builds the matrix G using KCL:
       v1  v2  v3  .. i_vs
    n1[                   ]
    n2[                   ]
    n3[                   ]
    ..[                   ]
    Vs[                   ]

    */
    size = nodes + vsources.size();

    //Initialise the size for each matrix to start building the values in the circuit
    I.assign(size,0);
    G.assign(size, std::vector<double> (size,0));
    V.assign(size, 0.0);

    
    for (int k=0; k<vsources.size(); k++){
        vsources[k]->row_setter(nodes + k); //sets the location of of the v sources and inductors 
    }
    //Iterate through the components and stamp each value
    for (int i=0; i<components.size(); i++){
        components[i]->stamp(G,I);
    }
}

void Circuit::gaussian_elimination(){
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

void Circuit::solve(){
    /*
    Solve for the unknown voltages using Gaussian's elimination
    */
    build_matrix();
    gaussian_elimination();
}

//Getting voltages/current of a specific component
double Circuit::get_voltage(const std::string& name){
    return find(name)->across(V);  
}

double Circuit::get_voltage(const std::string& name, double t){
    int idx = std::lround(t/dt);
    if (idx < 0 || idx >= static_cast<int>(history.size())){
        throw std::runtime_error("Requested time out of recorded history range");
    }
    return find(name)->across(history[idx]);
}

double Circuit::get_current(const std::string& name){
    return find(name)->current(V,V);
}

//For transient behaviour
double Circuit::get_current(const std::string& name, double t){
    int idx = std::lround(t/dt); //Find where the time interval lies in the history vector
    if (idx >= history.size()){
        throw std::runtime_error("Requested time out of recorded history range");
    }
    const std::vector<double>& now = history[idx];
    std::vector<double> prev;
    if (idx == 0) {
        prev.assign(now.size(), 0.0); //the current should always begin at 0
    }
    else {
        prev = history[idx - 1]; //Need the previous current value for dI
    }

    return find(name)->current(now,prev);
}

//Transient setters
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
    /*
    Simulates transient behaviour in components
        t_end - how long the simulation will last for
        dt - the time steps
    */
    if (dt <= 0 || t_end <= 0){
        throw std::runtime_error("t_end and dt must both be positive");
    }
    this->dt = dt;
    //Change behaviour from DC to transient
    this->dt = dt;
    for (auto* cap : capacitors) {
        cap->set_transience(true);
        cap->set_dt(dt);
        cap->set_v_prev(0.0); 
    }
    for (auto* ind : inductors) {
        ind->set_transience(true);
        ind->set_dt(dt);
        ind->set_i_prev(0.0); 
    }

    times.clear();
    history.clear();

    //Should always start at 0
    times.push_back(0.0);
    history.push_back(std::vector<double>(nodes + vsources.size(), 0.0));
    const int steps = static_cast<int>(std::lround(t_end / dt));
    for (int k = 1; k <= steps; k++){
        double t = k * dt;
        //keep building and storing the values until t_end
        build_matrix();
        solve();
        times.push_back(t);
        history.push_back(V);

        //set the previous values to this step's so the next step knows
        for (auto* cap : capacitors) {
            cap->set_v_prev(cap->across(V));
        }
        for (auto* ind : inductors) {
            ind->set_i_prev(V[ind->get_row()]);
        }
    }

    //Back to DC behaviour so a later solve() is a true DC analysis
    for (auto* cap : capacitors) {
        cap->set_transience(false);
    }
    for (auto* ind : inductors) {
        ind->set_transience(false);
    }
}
    


std::vector<double> Circuit::get_voltage_history(const std::string& name) const {
    /*
    Returns a history of voltages for a component for transient analysis
    Inputs:
        name - name of the component
    Outputs:
        result - the component's voltage history
    */
    const Component* comp = find(name);
    std::vector<double> result;
    result.reserve(history.size()); //allocate memory up front since we know how many values need to be put in
    for (const std::vector<double>& step : history) {
        result.push_back(comp->across(step));
    }
    return result;
}

std::vector<double> Circuit::get_current_history(const std::string& name) const {
    /*
    Returns a history of currents for a component for transient analysis
    Inputs:
        name - name of the component
    Outputs:
        result - the component's current history
    */
    const Component* comp = find(name);
    std::vector<double> result;
    result.reserve(history.size());
    std::vector<double> zeros(size, 0.0); //stands in for the step before t = 0 since everything starts uncharged
    const std::vector<double>* prev = &zeros; //There is no step before the first one
    for (size_t k = 0; k < history.size(); k++) {
        if (k > 0) {
            prev = &history[k - 1]; //Point at the previous step (no copy); capacitors need it for the change in voltage
        }
        result.push_back(comp->current(history[k], *prev));
    }
    return result;
}
