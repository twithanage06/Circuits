#pragma once
#include "components.hpp"

#include <cairo.h>
#include <utility>
#include <vector>
#include <memory>
#include <print>

struct Point {
    double x, y;
};

enum class Direction {
    Right, Down, Left, Up 
};

std::pair<double, double> component_wire_points(double x1);
std::pair<double, double>  draw_component_wire(cairo_t* cr, double x1, double y1);

void draw_label(cairo_t* cr, double x1, double y1, const std::string&name);
void draw_circle(cairo_t* cr, double x1, double y1, double r);
double draw_component(cairo_t* cr, double x1, double y1, char c1);

double draw_resistor(cairo_t* cr, double x1, double y1);
double draw_capacitor(cairo_t* cr, double x1, double y1);
double draw_inductor(cairo_t* cr, double x1, double y1);

double draw_voltage_source(cairo_t* cr, double x1, double y1);
double draw_current_source(cairo_t* cr, double x1, double y1);
void draw_ground(cairo_t* cr, double x1, double y1);

double draw_parallel(cairo_t* cr, double x1, double y1, char c1, char c2);

void visualise(const std::vector<std::unique_ptr<Component>>& components);
