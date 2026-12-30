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

bool same_node(int a,int b){
    return a==b;
}

bool try_parallel(std::vector<Block>& blocks) {
    for (size_t i = 0; i < blocks.size(); i++) {
        for (size_t j = i + 1; j < blocks.size(); j++) {
            const Block& a = blocks[i];
            const Block& b = blocks[j];
            bool same = (a.n1 == b.n1 && a.n2 == b.n2);
            bool swapped = (a.n1 == b.n2 && a.n2 == b.n1);
            if (same || swapped) {
                Block merged = {Type::Parallel, a.n1, a.n2, nullptr, {}};
                for (const Block* x : {&a, &b}) {
                    if (x->branch == Type::Parallel) {
                        for (const Block& child : x->children) {
                            merged.children.push_back(child);
                        }
                    }
                    else {
                        merged.children.push_back(*x);
                    }
                }
                blocks.erase(blocks.begin() + j);
                blocks.erase(blocks.begin() + i);
                blocks.push_back(merged);
                return true;
            }
        }
    }
    return false;
}

bool try_series(std::vector<Block>& blocks, int top, int bottom, int max_node) {
    // 1. count how many blocks touch each node
    std::vector<int> count(max_node + 1, 0);
    for (const Block& blk : blocks) {
        count[blk.n1]++;
        count[blk.n2]++;
    }

    for (int m = 0; m <= max_node; m++) {
        if (count[m] != 2 || m == top || m == bottom){
            continue;
        } 
        int i = -1, j = -1;
        for (size_t k = 0; k < blocks.size(); k++) {
            if (blocks[k].n1 == m || blocks[k].n2 == m) {
                if (i == -1){
                    i = k; 
                }
                else{
                    j = k;
                }             
            }
        }
        if (j == -1){
            continue;
        } 

        const Block& a = blocks[i];
        const Block& b = blocks[j];
        int a_outer;
        int b_outer;
        if (a.n1 == m){
            a_outer = a.n2;
        } 
        else{
            a_outer = a.n1;
        }
        if (b.n1 == m){
            b_outer = b.n2;
        } 
        else{
            b_outer = b.n1;
        }

        Block merged = {Type::Series, a_outer, b_outer, nullptr, {a, b}};

        blocks.erase(blocks.begin() + j);
        blocks.erase(blocks.begin() + i);
        blocks.push_back(merged);
        return true;
    }
    return false;
}

double block_width(const Block& b) {
    const double LENGTH = 2 * WIRE_WIDTH + COMPONENT_WIDTH;
    if (b.branch == Type::Single){
        return LENGTH;
    } 
    double w = 0;
    for (const Block& c : b.children) {
        if (b.branch == Type::Series){
            w += block_width(c); 
        }
        else{
            w = std::max(w, block_width(c)); 
        }                              
    }
    return w;
}

double block_height(const Block& b) {
    const double ROW = COMPONENT_WIDTH + 30;   
    if (b.branch == Type::Single){
        return ROW;
    } 
    double h = 0;
    for (const Block& c : b.children) {
        if (b.branch == Type::Parallel){
            h += block_height(c);
        }
        else{
            h = std::max(h, block_height(c));
        }
    }
    return h;
}

Block build_layout(const std::vector<std::unique_ptr<Component>>& components){
    int max_node = 0;
    for (const auto& NODE: components){
        auto [n1, n2] = NODE->get_nodes();
        max_node = std::max({max_node, n1, n2});
    }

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

    const auto& anchor = components[source];
    auto [n1, n2] = anchor->get_nodes();
    int start_node, end_node;
    if (components[source]->type() == 'V') {
        start_node = n1;  
        end_node = n2;  
    } 
    else {               
        start_node = n2;
        end_node = n1;
    }

    std::vector<Block> blocks;
    for (const auto& comp : components) {
        if (comp.get() == anchor.get()){
            continue;
        } 
        auto [n1, n2] = comp->get_nodes();
        blocks.push_back({Type::Single, n1, n2, comp.get(), {}});
    }

    bool changed = true;
    while (changed) {
        changed = try_parallel(blocks) || try_series(blocks, start_node, end_node, max_node);
    }

    if (blocks.size() != 1) {
        throw std::runtime_error("Circuit isn't series-parallel, can't lay out");
    }
    return blocks[0];
}

Point draw_block(cairo_t* cr, const Block& b, Point start, int from_node, bool is_last) {
    if (b.branch == Type::Single) {
        auto [n1, n2] = b.comp->get_nodes();
        bool forwards = (n1 == from_node);
        char t = b.comp->type();
        bool flip = (t == 'V' && forwards) || (t == 'I' && !forwards);
        return draw_rotated(cr, start, Direction::Right, t, b.comp->get_name(), flip);
    }

    if (b.branch == Type::Series) {
        std::vector<const Block*> order;
        for (const Block& c : b.children) {
            order.push_back(&c);
        }
        if (from_node == b.n2) {
            std::reverse(order.begin(), order.end());
        }
        Point pos = start;
        int node = from_node;
        for (size_t k = 0; k < order.size(); k++) {
            const Block* c = order[k];
            bool last_child = is_last && (k == order.size() - 1);
            pos = draw_block(cr, *c, pos, node, last_child);
            if (c->n1 == node) {
                node = c->n2;
            }
            else {
                node = c->n1;
            }
        }
        return pos;
    }

    double W = block_width(b);
    double right_x = start.x + W;
    double y = start.y;
    for (const Block& c : b.children) {
        Point branch_start = {start.x, y};
        if (y != start.y) {
            draw_wire(cr, start, branch_start);
        }
        Point e = draw_block(cr, c, branch_start, from_node);
        draw_wire(cr, e, {right_x, y});
        if (y != start.y) {
            draw_wire(cr, {right_x, y}, {right_x, start.y});
        }
        if (y != start.y && &c != &b.children.back()) {
            draw_dot(cr, start.x, y);
            draw_dot(cr, right_x, y);
        }
        y += block_height(c);
    }
    draw_dot(cr, start.x, start.y);
    if (!is_last) {
        draw_dot(cr, right_x, start.y);
    }
    return {right_x, start.y};
}

void print_block(const Block& b, int depth) {
    std::string indent(depth * 2, ' ');
    if (b.branch == Type::Single) {
        std::print("{}{} ({}–{})\n", indent, b.comp->get_name(), b.n1, b.n2);
    } else {
        std::print("{}{} ({}–{})\n", indent, b.branch == Type::Series ? "Series" : "Parallel", b.n1, b.n2);
        for (const Block& child : b.children) {
            print_block(child, depth + 1);
        }
    }
}

const Block* last_block(const Block& b, int from_node) {
    if (b.branch != Type::Series) {
        return &b;
    }
    std::vector<const Block*> order;
    for (const Block& c : b.children) {
        order.push_back(&c);
    }
    if (from_node == b.n2) {
        std::reverse(order.begin(), order.end());
    }
    int node = from_node;
    for (size_t k = 0; k + 1 < order.size(); k++) {
        if (order[k]->n1 == node) {
            node = order[k]->n2;
        }
        else {
            node = order[k]->n1;
        }
    }
    return last_block(*order.back(), node);
}

void visualise(const std::vector<std::unique_ptr<Component>>& components){
    const double LENGTH = 2 * WIRE_WIDTH + COMPONENT_WIDTH;
    const double ROW = COMPONENT_WIDTH + 30;
    const double MARGIN = 20;
    const double LABEL_SPACE = COMPONENT_WIDTH / 2 + 20;
    const double STUB = WIRE_WIDTH;
    const int scale = 3;

    int source = -1;
    for (size_t i = 0; i < components.size(); i++) {
        char t = components[i]->type();
        if (t == 'V' || t == 'I') {
            source = i;
            break;
        }
    }
    if (source == -1) {
        throw std::runtime_error("No source found within added components");
    }

    const auto& anchor = components[source];
    auto [n1, n2] = anchor->get_nodes();
    int start_node;
    if (anchor->type() == 'V') {
        start_node = n1;
    }
    else {
        start_node = n2;
    }

    Block root = build_layout(components);
    double lowest_branch = block_height(root) - ROW;
    double circuit_w = STUB + block_width(root);
    double circuit_h = std::max(LENGTH, lowest_branch + COMPONENT_WIDTH / 2 + 20);

    const Point ORIGIN = {MARGIN + LABEL_SPACE, MARGIN + LABEL_SPACE + LENGTH};
    double top_y = ORIGIN.y - LENGTH;
    double bottom_y = top_y + circuit_h;

    int width = static_cast<int>(ORIGIN.x + circuit_w + MARGIN);
    int height = static_cast<int>(bottom_y + MARGIN);

    cairo_surface_t* surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width * scale, height * scale);
    cairo_t* cr = cairo_create(surface);
    cairo_scale(cr, scale, scale);
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_set_line_width(cr, 1);

    Point top = draw_rotated(cr, ORIGIN, Direction::Up, anchor->type(), anchor->get_name());

    Point a = {top.x + STUB, top.y};
    draw_wire(cr, top, a);
    Point end = draw_block(cr, root, a, start_node, true);

    draw_wire(cr, end, {end.x, bottom_y});
    draw_wire(cr, {end.x, bottom_y}, {ORIGIN.x, bottom_y});
    if (bottom_y > ORIGIN.y) {
        draw_wire(cr, {ORIGIN.x, bottom_y}, ORIGIN);
    }

    const Block* last = last_block(root, start_node);
    if (last->branch == Type::Parallel) {
        double drop = block_height(*last) - block_height(last->children.back());
        draw_dot(cr, end.x, end.y + drop);
    }

    cairo_surface_write_to_png(surface, "circuit.png");
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
}