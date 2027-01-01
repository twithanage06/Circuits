#pragma once
#include "components.hpp"

#include <cairo.h>
#include <utility>
#include <vector>
#include <memory>
#include <print>
#include <cairo-svg.h>

struct Point {
    double x, y;
};

enum class Direction {
    Right, Down, Left, Up 
};

enum class Type{
    Single,
    Series,
    Parallel
};

struct Block{ //works much like a tree
    Type branch;
    int n1, n2;
    const Component* comp = nullptr;
    std::vector<Block> children; 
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

Point draw_block(cairo_t* cr, const Block& b, Point start, int from_node, bool is_last = false);
void visualise(const std::vector<std::unique_ptr<Component>>& components, const std::string& FILE_NAME);
bool try_parallel(std::vector<Block>& blocks);
bool try_series(std::vector<Block>& blocks, int top, int bottom, int max_node);

Block build_layout(const std::vector<std::unique_ptr<Component>>& components);
void print_block(const Block& b, int depth = 0);