#include "visualise.hpp"
#include <numbers>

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

void draw_label(cairo_t* cr, double x, double y, const std::string& name){
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 9.0);
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_text_extents_t ext;
    cairo_text_extents(cr, name.c_str(), &ext);
    double tx = x+(COMPONENT_WIDTH/2) - (ext.width / 2 + ext.x_bearing);
    cairo_move_to(cr, tx, y-5);
    cairo_show_text(cr, name.c_str());
}

void draw_circle(cairo_t* cr, double x1, double y1, double r){
    cairo_new_sub_path(cr);
    cairo_arc(cr, x1, y1, r, 0, 2 * std::numbers::pi);
}

double draw_resistor(cairo_t* cr, double x1, double y1, const std::string& name){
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
    draw_label(cr, starting_point, y1-RES_HEIGHT, name);
    return end_point + WIRE_WIDTH;
}

double draw_capacitor(cairo_t* cr, double x1, double y1, const std::string& name){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    double current_point = starting_point;
    const double CAP_HEIGHT = COMPONENT_WIDTH/2;
    cairo_move_to(cr, current_point, y1);
    cairo_line_to(cr, current_point, y1-CAP_HEIGHT);
    cairo_line_to(cr, current_point, y1+CAP_HEIGHT);
    cairo_move_to(cr, end_point, y1);
    cairo_line_to(cr, end_point, y1-CAP_HEIGHT);
    cairo_line_to(cr, end_point, y1+CAP_HEIGHT);
    draw_label(cr, starting_point, y1-CAP_HEIGHT, name);
    return end_point + WIRE_WIDTH;
}

double draw_inductor(cairo_t* cr, double x1, double y1, const std::string& name){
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
    draw_label(cr, starting_point, y1-HEIGHT, name);               
    return end_point + WIRE_WIDTH;
}

double draw_voltage_source(cairo_t* cr, double x1, double y1, const std::string& name){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    const double RADIUS = COMPONENT_WIDTH/2;
    double c = starting_point+RADIUS;
    draw_circle(cr, c, y1, RADIUS);
    double plus_pos = y1 - (RADIUS/2);
    cairo_move_to(cr,c, plus_pos);
    cairo_line_to(cr, c, plus_pos-5);
    cairo_line_to(cr, c, plus_pos+5);
    cairo_move_to(cr,c, plus_pos);
    cairo_line_to(cr, c-5, plus_pos);
    cairo_line_to(cr, c+5, plus_pos);

    double neg_pos = y1 + (RADIUS/2);
    cairo_move_to(cr,c, neg_pos);
    cairo_line_to(cr, c-5, neg_pos);
    cairo_line_to(cr, c+5, neg_pos);
    draw_label(cr, starting_point, y1-RADIUS, name); 
    return end_point + WIRE_WIDTH;
}

double draw_current_source(cairo_t* cr, double x1, double y1, const std::string& name){
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    const double RADIUS = COMPONENT_WIDTH/2;
    double c = starting_point+RADIUS;
    draw_circle(cr, c, y1, RADIUS);
    cairo_move_to(cr,c, y1);
    cairo_line_to(cr, c, y1-10);
    cairo_line_to(cr, c, y1+10);
    cairo_move_to(cr,c, y1-10);
    cairo_line_to(cr, c-3, y1-5);
    cairo_move_to(cr,c, y1-10);
    cairo_line_to(cr, c+3, y1-5);
    draw_label(cr, starting_point, y1-RADIUS, name); 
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

double draw_component(cairo_t* cr, double x1, double y1, char c1, const std::string& name){
    double end_point;
    switch (c1) {
        case 'R':
            end_point = draw_resistor(cr, x1, y1, name);
            break;
        case 'C':
            end_point = draw_capacitor(cr, x1, y1, name);
            break;
        case 'L':
            end_point = draw_inductor(cr, x1, y1, name);
            break;
    }
    return end_point;
}

double draw_parallel(cairo_t* cr, double x1, double y1, char c1, char c2, const std::string& name1, const std::string& name2){
    double y_p1 = y1-25;
    double y_p2 = y1+25;
    cairo_move_to(cr,x1, y1);
    cairo_line_to(cr, x1, y_p1);
    double end_point_p1 = draw_component(cr, x1, y_p1,c1, name1);
    cairo_move_to(cr,end_point_p1, y_p1);
    cairo_line_to(cr, end_point_p1, y1);

    cairo_move_to(cr,x1, y1);
    cairo_line_to(cr, x1, y_p2);
    double end_point_p2 = draw_component(cr, x1, y_p2,c2, name2);
    cairo_move_to(cr,end_point_p2, y_p2);
    cairo_line_to(cr, end_point_p2, y1);

    cairo_move_to(cr, end_point_p2, y1);
    cairo_line_to(cr, end_point_p2+WIRE_WIDTH, y1);   
    return end_point_p2+WIRE_WIDTH;
}

int main(){
    const int scale = 3;
    double end_point;
    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 900 * scale, 200 * scale);
    cairo_t* cr = cairo_create(surface);
    cairo_scale(cr, scale, scale);
    cairo_set_source_rgb(cr, 1, 1, 1);   // white background
    cairo_paint(cr);
    end_point = draw_voltage_source(cr, 0, 100, "Vs");
    end_point = draw_current_source(cr, end_point, 100, "Is");
    end_point = draw_resistor(cr, end_point, 100, "R1");
    end_point = draw_capacitor(cr, end_point, 100, "C1");
    end_point = draw_inductor(cr, end_point, 100, "L1");
    end_point = draw_parallel(cr, end_point, 100, 'R', 'C', "R2", "C2");
    end_point = draw_parallel(cr, end_point, 100, 'R', 'L', "R3", "L2");
    end_point = draw_parallel(cr, end_point, 100, 'L', 'C', "L3", "C3");
    draw_ground(cr, end_point, 100);
    std::print("{}\n", end_point);
    cairo_stroke(cr);
    cairo_surface_write_to_png(surface, "test.png");
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
    return 0;
}