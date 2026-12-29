#include "visualise.hpp"
#include <numbers>
#include <stdexcept>

const int COMPONENT_WIDTH = 40;
const int WIRE_WIDTH = 30;

std::pair<double, double> component_wire_points(double x1){
    return {x1+WIRE_WIDTH, x1+WIRE_WIDTH+COMPONENT_WIDTH};
}
std::pair<double, double> draw_component_wire(cairo_t* cr, double x1, double y1){
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_set_line_width(cr, 1);
    cairo_move_to(cr, x1, y1);
    auto [ep1, sp1] = component_wire_points(x1);
    cairo_line_to(cr, ep1, y1);
    cairo_move_to(cr, sp1, y1);
    auto [ep2, ignore] = component_wire_points(sp1);
    cairo_line_to(cr, ep2, y1);
    return {ep1,sp1};
}

void draw_dot(cairo_t* cr, double x, double y){
    cairo_stroke(cr);
    cairo_new_sub_path(cr);
    cairo_arc(cr, x, y, 2, 0, 2 * std::numbers::pi);
    cairo_fill(cr);
}

void draw_wire(cairo_t* cr, Point from, Point to) {
    cairo_move_to(cr, from.x, from.y);
    cairo_line_to(cr, to.x, to.y);
    cairo_stroke(cr);
} 

void draw_label(cairo_t* cr, double x, double y, const std::string& name){
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 9.0);
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_text_extents_t ext;
    cairo_text_extents(cr, name.c_str(), &ext);
    double tx = x - (ext.width / 2 + ext.x_bearing);
    cairo_move_to(cr, tx, y-5);
    cairo_show_text(cr, name.c_str());
}

void draw_circle(cairo_t* cr, double x1, double y1, double r){
    cairo_new_sub_path(cr);
    cairo_arc(cr, x1, y1, r, 0, 2 * std::numbers::pi);
}

double draw_resistor(cairo_t* cr, double x1, double y1){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    double current_point = starting_point;
    bool past_endpoint = false;
    const int ZIG_ZAG_WIDTH = COMPONENT_WIDTH/8;
    cairo_move_to(cr, starting_point, y1);
    const double RES_HEIGHT = COMPONENT_WIDTH/2;
    while (current_point<=end_point){
        current_point += ZIG_ZAG_WIDTH;
        cairo_line_to(cr, current_point, y1-RES_HEIGHT);
        cairo_move_to(cr, current_point, y1-RES_HEIGHT);
        current_point += ZIG_ZAG_WIDTH;
        cairo_line_to(cr, current_point, y1);
        cairo_move_to(cr, current_point, y1);
        current_point += ZIG_ZAG_WIDTH;
        if (current_point <= end_point){
            past_endpoint =true;
            cairo_line_to(cr, current_point, y1+RES_HEIGHT);
            cairo_move_to(cr, current_point, y1+RES_HEIGHT);
        }
    }
    return end_point + WIRE_WIDTH;
}

double draw_capacitor(cairo_t* cr, double x1, double y1){
    const double CAPACITOR_WIRE = 12.5;
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    double current_point = starting_point;
    cairo_move_to(cr, current_point, y1);
    cairo_line_to(cr, current_point+CAPACITOR_WIRE, y1);
    cairo_move_to(cr, end_point, y1);
    cairo_line_to(cr, end_point-CAPACITOR_WIRE, y1);
    current_point += CAPACITOR_WIRE;
    end_point -= CAPACITOR_WIRE;
    const double CAP_HEIGHT = COMPONENT_WIDTH/2;
    cairo_move_to(cr, current_point, y1);
    cairo_line_to(cr, current_point, y1-CAP_HEIGHT);
    cairo_line_to(cr, current_point, y1+CAP_HEIGHT);
    cairo_move_to(cr, end_point, y1);
    cairo_line_to(cr, end_point, y1-CAP_HEIGHT);
    cairo_line_to(cr, end_point, y1+CAP_HEIGHT);
    return end_point + WIRE_WIDTH+CAPACITOR_WIRE;
}

double draw_inductor(cairo_t* cr, double x1, double y1){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);

    const double pi = std::numbers::pi;
    const int LOOPS = 4;
    const double R = COMPONENT_WIDTH / 6;
    const double s = (end_point - starting_point - 2 * R) / (LOOPS - 1);
    const double x0 = starting_point + R;
    const double HEIGHT = COMPONENT_WIDTH / 2;   

    cairo_save(cr);                 
    cairo_translate(cr, 0, y1);           
    cairo_scale(cr, 1, HEIGHT / R);       

    cairo_new_sub_path(cr);
    for (int k = 0; k < LOOPS; k++) {
        double xk = x0 + k * s;
        cairo_arc(cr, xk, 0, R, pi, 2 * pi);                 
        if (k < LOOPS - 1) {
            cairo_arc(cr, xk + s / 2, 0, R - s / 2, 0, pi);
        }
    }
    cairo_restore(cr);            
    return end_point + WIRE_WIDTH;
}

double draw_voltage_source(cairo_t* cr, double x1, double y1){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    const double RADIUS = COMPONENT_WIDTH/2;
    double c = starting_point+RADIUS;
    draw_circle(cr, c, y1, RADIUS);
    double plus_s = c+5;
    cairo_move_to(cr,plus_s, y1);
    cairo_line_to(cr, plus_s+10, y1);
    cairo_move_to(cr,plus_s+5, y1);
    cairo_line_to(cr, plus_s+5, y1+5);
    cairo_move_to(cr,plus_s+5, y1);
    cairo_line_to(cr, plus_s+5, y1-5);

    double neg_c = c-10;
    cairo_move_to(cr,neg_c, y1);
    cairo_line_to(cr, neg_c, y1-5);
    cairo_line_to(cr, neg_c, y1+5);
    return end_point + WIRE_WIDTH;
}

double draw_current_source(cairo_t* cr, double x1, double y1){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    const double RADIUS = COMPONENT_WIDTH/2;
    double c = starting_point+RADIUS;
    draw_circle(cr, c, y1, RADIUS);
    cairo_move_to(cr,c, y1);
    cairo_line_to(cr, c-10, y1);
    cairo_line_to(cr, c+10, y1);
    cairo_move_to(cr,c+10, y1);
    cairo_line_to(cr, c+5, y1-3);
    cairo_move_to(cr,c+10, y1);
    cairo_line_to(cr, c+5, y1+3);
    return end_point + WIRE_WIDTH; 
}

void draw_ground(cairo_t* cr, double x1, double y1){
    const int LINES = 3;
    const double HALF_WIDTH = 6;
    const double SHRINK = 2;        
    const double GAP = 2;           

    double x_pos = x1;
    double y_pos = y1+5;

    
    cairo_move_to(cr, x1, y1);
    cairo_line_to(cr, x_pos, y_pos);

    double half = HALF_WIDTH;
    for (int i = 0; i < LINES; i++) {
        cairo_move_to(cr, x_pos - half, y_pos);   
        cairo_line_to(cr, x_pos + half, y_pos);   
        half -= SHRINK;                           
        y_pos += GAP;                             
    }
}

double draw_component(cairo_t* cr, double x1, double y1, char c1){
    double end_point;
    switch (c1) {
        case 'R':
            end_point = draw_resistor(cr, x1, y1);
            break;
        case 'C':
            end_point = draw_capacitor(cr, x1, y1);
            break;
        case 'L':
            end_point = draw_inductor(cr, x1, y1);
            break;
        case 'V':
            end_point = draw_voltage_source(cr, x1, y1);
            break;
        case 'I':
            end_point = draw_current_source(cr, x1, y1);
            break;
        default:
            throw std::runtime_error("Unsupported Component");
    }
    return end_point;
}

double draw_parallel(cairo_t* cr, double x1, double y1, char c1, char c2){
    double y_p1 = y1-25;
    double y_p2 = y1+25;
    cairo_move_to(cr,x1, y1);
    draw_dot(cr,x1,y1);
    cairo_move_to(cr,x1, y1);
    cairo_line_to(cr, x1, y_p1);
    double end_point_p1 = draw_component(cr, x1, y_p1,c1);
    cairo_move_to(cr,end_point_p1, y_p1);
    cairo_line_to(cr, end_point_p1, y1);

    cairo_move_to(cr,x1, y1);
    cairo_line_to(cr, x1, y_p2);
    double end_point_p2 = draw_component(cr, x1, y_p2,c2);
    cairo_move_to(cr,end_point_p2, y1);
    draw_dot(cr,end_point_p2, y1);
    cairo_move_to(cr,end_point_p2, y_p2);
    cairo_line_to(cr, end_point_p2, y1);
    
    cairo_move_to(cr, end_point_p2, y1);
    cairo_line_to(cr, end_point_p2+WIRE_WIDTH, y1);   
    return end_point_p2+WIRE_WIDTH;
}

Point draw_rotated(cairo_t* cr, Point start, Direction dir, char type, const std::string& name, bool flip = false) {
    const double pi = std::numbers::pi;
    const double LENGTH = 2 * WIRE_WIDTH + COMPONENT_WIDTH;

    double angle = 0;
    switch (dir) {
        case Direction::Right:
            angle = 0;
            break;
        case Direction::Down:  
            angle = pi / 2;       
            break;
        case Direction::Left:  
            angle = pi;           
            break;
        case Direction::Up:    
            angle = 3 * pi / 2;   
            break;
    }

    Point end = start;
    switch (dir) {
        case Direction::Right: 
            end = {start.x + LENGTH, start.y}; 
            break;
        case Direction::Down:  
            end = {start.x, start.y + LENGTH}; 
            break;
        case Direction::Left:  
            end = {start.x - LENGTH, start.y}; 
            break;
        case Direction::Up:    
            end = {start.x, start.y - LENGTH}; 
            break;
    }

    cairo_save(cr);
    if (flip) {
        cairo_translate(cr, end.x, end.y);    // start from the far end...
        cairo_rotate(cr, angle + pi);         // ...pointing back the other way
    } else {
        cairo_translate(cr, start.x, start.y);
        cairo_rotate(cr, angle);
    }
    draw_component(cr, 0, 0, type);
    cairo_stroke(cr);
    cairo_restore(cr);

    Point mid = {(start.x + end.x) / 2, (start.y + end.y) / 2};
    double text_angle = angle;
    const int CLEARANCE = 5;
    const int FONT_SIZE = 9;
    double offset = -(COMPONENT_WIDTH / 2.5 + CLEARANCE + FONT_SIZE);
    if (dir == Direction::Left) {
        text_angle = 0;
        offset = COMPONENT_WIDTH / 1.5 + CLEARANCE + FONT_SIZE;
    }

    cairo_save(cr);
    cairo_translate(cr, mid.x, mid.y);
    cairo_rotate(cr, text_angle);
    draw_label(cr, 0, offset, name);
    cairo_restore(cr);

    return end;
}

void visualise(const std::vector<std::unique_ptr<Component>>& components){
    int component_amt = components.size();
    const Point ORIGIN = {50, 170};
    const int BUFFER = 100;
    const int WIDTH = (component_amt*((WIRE_WIDTH*2)+COMPONENT_WIDTH))+BUFFER;
    const int scale = 3;
    double end_point;
    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, WIDTH * scale, 250 * scale);
    cairo_t* cr = cairo_create(surface);
    cairo_scale(cr, scale, scale);
    cairo_set_source_rgb(cr, 1, 1, 1); //white background
    cairo_paint(cr);
    cairo_set_source_rgb(cr, 0, 0, 0);  
    cairo_set_line_width(cr, 1);         

    int current_node = 0;
    char type;
    std::string name;
    std::vector<bool> used(components.size(), false);
    int source = -1;
    for (size_t i = 0; i < components.size(); i++) {
        const auto& comp = components[i];
        char t = comp->type();
        if (t == 'V' || t == 'I'){
            source = i;
            break;
        }
    }
    if (source == -1) {
        throw std::runtime_error("No source found within added components");
    }

    used[source] = true;
    const auto& comp = components[source];
    auto [n1, n2] = comp->get_nodes();
    int start_node, end_node;
    if (components[source]->type() == 'V') {
        start_node = n1;  
        end_node = n2;  
    } 
    else {               
        start_node = n2;
        end_node = n1;
    }
    Point pos = ORIGIN;                    
    pos = draw_rotated(cr, pos, Direction::Up, components[source]->type(), components[source]->get_name());
    current_node = start_node;

    while (current_node != end_node) {
        int next = -1;
        int other = -1;
        bool forwards = false;

        for (size_t i = 0; i < components.size(); i++) {
            if (used[i]){
                continue;
            } 
            auto [n1, n2] = components[i]->get_nodes();
            if (n1 == current_node) { 
                next = i;
                other = n2; 
                type = components[i]->type();
                name = components[i]->get_name();
                used[i] = true;
                forwards = true;
                break; 
            }
            if (n2 == current_node) { 
                next = i; 
                other = n1; 
                type = components[i]->type();
                name = components[i]->get_name();
                used[i] = true;
                forwards = false;
                break; 
            }
        }        // draw components[next] going Right, update pos

        if (next == -1) {
            throw std::runtime_error("Circuit is not a closed loop: dead end at node " + std::to_string(current_node));
        }
        bool flip = false;
        if ((type == 'V' && forwards) || (type == 'I' && !forwards)){
            flip = true;
        }

        pos = draw_rotated(cr, pos, Direction::Right, type, name, flip);
        current_node = other;
        
    }

    
    Point corner = {pos.x, ORIGIN.y};
    draw_wire(cr, pos, corner);    
    draw_wire(cr, corner, ORIGIN);

    cairo_surface_write_to_png(surface, "circuit.png");
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
}
