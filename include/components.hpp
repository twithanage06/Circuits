#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <utility>

const std::pair<std::string, std::string> split(const std::string& phrase, char obj);

//A general class for each of the components (values every component requires)
class Component{
    protected:
        const std::string name;
        int n1, n2;
    public:
        double across(const std::vector<double>& V) const;
        const std::string& get_name() const;
        const std::pair<int, int> get_nodes() const;
        virtual double get_value() const = 0;
        virtual double current(const std::vector<double>& V, const std::vector<double>& V_prev) const = 0;
        virtual char type() const = 0;
        Component(const std::string& name,int n1, int n2): name(name), n1(n1), n2(n2) {}
        virtual void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const = 0; //This being virtual helps the compiler know which stamp we talk about specifically without clarification
        virtual ~Component() = default;
};

//Specific component classes
class CurrentSource: public Component{
    private:
        double A;
    public:
        CurrentSource(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  A(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
        double get_value() const override;
        double current(const std::vector<double>& V, const std::vector<double>& V_prev) const override;
        char type() const override;
};

class VoltageSource: public Component{
    private:
        double E;
        int row; //row in the matrix G
    public:
        VoltageSource(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  E(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
        double get_value() const override;
        void row_setter(int r);
        int get_row() const;
        double current(const std::vector<double>& V, const std::vector<double>& V_prev) const override;
        char type() const override;
};

class Resistor: public Component{
    private:
        double R;
    public:
        Resistor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  R(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
        double get_value() const override;
        double current(const std::vector<double>& V, const std::vector<double>& V_prev) const override;
        char type() const override;
};

class Capacitor: public Component{
    private:
        double C;
        double dt = 0;
        double v_prev = 0;
        bool transient = false;
    public:
        Capacitor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), C(value) {}
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
        double get_value() const override;
        double current(const std::vector<double>& V, const std::vector<double>& V_prev) const override;
        void set_dt(double set_dt);
        void set_v_prev(double set_v_prev);
        void set_transience(bool set_flag);
        char type() const override;
};

class Inductor : public VoltageSource {
private:
    double L;
    double dt = 0;
    double i_prev = 0;
    bool transient = false;
public:
    Inductor(const std::string& name, int n1, int n2, double value): VoltageSource(name, n1, n2, 0.0), L(value) {}
    void stamp(std::vector<std::vector<double>>& G,std::vector<double>& I) const override;
    double get_value() const override;
    void set_dt(double set_dt);
    void set_i_prev(double set_i_prev);
    void set_transience(bool set_flag);
    double current(const std::vector<double>& V, const std::vector<double>& /*V_prev*/) const override;
    char type() const override;
};

//The entire circuit
class Circuit{
    private:
        int nodes = 0;
        int size = 0;
        double dt = 0;
        std::vector<double> times;
        std::vector<std::vector<double>> history;
        std::vector<VoltageSource*> vsources;
        std::vector<Capacitor*> capacitors;
        std::vector<Inductor*> inductors; 
        std::vector<std::vector<double>> G; //The conductance where each row is a KCL equation for an node and a value is the conductance (1/R)
        std::vector<double> I; //Current at each node
        std::vector<double> V; //Voltage at each node
        std::vector<std::unique_ptr<Component>> components; //The components that make the circuit
        const Component* find(const std::string& name) const;
        void build_matrix();
        void gaussian_elimination();
    public:
        void add_resistor(const std::string& name, int n1, int n2, double value);
        void add_capacitor(const std::string& name, int n1, int n2, double value);
        void add_inductor(const std::string& name, int n1, int n2, double value);
        void add_current_source(const std::string& name, int n_from, int n_to, double value);
        void add_voltage_source(const std::string& name, int n_plus, int n_minus, double value);
        void solve();
        void check_name(const std::string& name) const;
        void transient(double t_end, double dt);
        double get_voltage(const std::string& name);
        double get_voltage(const std::string& name, double t);
        double get_current(const std::string& name);
        double get_current(const std::string& name, double t);
        std::vector<double> get_voltage_history(const std::string& name) const;
        std::vector<double> get_current_history(const std::string& name) const;
        int get_node_amt();
        const std::vector<double>& get_times() const;
        const std::vector<std::unique_ptr<Component>>& get_components() const;
        
};


