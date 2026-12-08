#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>


class Component{
    protected:
        const std::string name;
        int n1, n2;
    public:
        Component(const std::string& name,int n1, int n2): name(name), n1(n1), n2(n2) {}
        virtual void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const = 0;
        virtual ~Component() = default;
};

class Resistor: public Component{
    private:
        double R;
    public:
        Resistor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  R(value) {}
        double get_value();
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class Capacitor: public Component{
    private:
        double C;
    public:
        Capacitor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), C(value) {}
        double get_value();
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class Inductor: public Component{
    private:
        double L;
    public:
        Inductor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), L(value) {}
        double get_value();
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class CurrentSource: public Component{
    private:
        double A;
    public:
        CurrentSource(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  A(value) {}
        double get_value();
        void stamp(std::vector<std::vector<double>>& G, std::vector<double>& I) const override;
};

class Circuit{
    private:
        int nodes;
        std::vector<std::vector<double>> G;
        std::vector<double> I;
        std::vector<std::unique_ptr<Component>> components;
    public:
        void add_resistor(const std::string& name, int n1, int n2, double value);
        void add_capacitor(const std::string& name, int n1, int n2, double value);
        void add_inductor(const std::string& name, int n1, int n2, double value);
        void add_current_source(const std::string& name, int n1, int n2, double value);
        void build_matrix();
};