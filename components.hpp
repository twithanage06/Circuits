#pragma once
#include <string>

class Component{
    protected:
        const std::string name;
        int n1, n2;
    public:
        Component(const std::string& name,int n1, int n2): name(name) {}
};

class Resistor: public Component{
    private:
        double value;
    public:
        Resistor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2),  value(value) {}
        double get_value();
};

class Capacitor: public Component{
    private:
        double value;
    public:
        Capacitor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), value(value) {}
        double get_value();
};

class Inductor: public Component{
    private:
        double value;
    public:
        Inductor(const std::string& name, int n1, int n2, double value): Component(name,n1,n2), value(value) {}
        double get_value();
};


