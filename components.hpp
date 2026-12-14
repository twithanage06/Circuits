#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <utility>

//A general class for each of the components (values every component requires)
class Component{
    protected:
        const std::string name;
        int n1, n2;
    public:
        const std::string& get_name() const;
        const std::pair<double, double> get_nodes();
        Component(const std::string& name,int n1, int n2): name(name), n1(n1), n2(n2) {}
        virtual void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const = 0; //This being virtual helps the compiler know which stamp we talk about specifically without clarification
        virtual ~Component() = default;
};
//Specific component classes
class Resistor: public Component{
    private:
        double R;
    public:
        Resistor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  R(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class Capacitor: public Component{
    private:
        double C;
    public:
        Capacitor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), C(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class Inductor: public Component{
    private:
        double L;
    public:
        Inductor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), L(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class CurrentSource: public Component{
    private:
        double A;
    public:
        CurrentSource(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  A(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class VoltageSource: public Component{
    private:
        double V;
        int row;
    public:
        VoltageSource(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  V(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
        void row_setter(int r);
};

//The entire circuit
class Circuit{
    private:
        int nodes = 0;
        int size;
        std::vector<VoltageSource*> vsources;
        std::vector<std::vector<double>> G; //The conductance where each row is a KCL equation for an node and a value is the conductance (1/R)
        std::vector<double> I; //Current at each node
        std::vector<double> V; //Voltage at each node
        std::vector<std::unique_ptr<Component>> components; //The components that make the circuit
    public:
        void add_resistor(const std::string& name, int n1, int n2, double value);
        void add_capacitor(const std::string& name, int n1, int n2, double value);
        void add_inductor(const std::string& name, int n1, int n2, double value);
        void add_current_source(const std::string& name, int n1, int n2, double value);
        void add_voltage_source(const std::string& name, int n1, int n2, double value);
        void build_matrix();
        void solve();
        double get_voltage(const std::string& name);
};