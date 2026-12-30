//visualise.cpp 
//Turns a user defined circuit into a proper schematic using Cairo

#include "visualise.hpp"
#include <numbers>
#include <stdexcept>
#include <string>


const int COMPONENT_WIDTH = 40;
const int WIRE_WIDTH = 30;

std::pair<double, double> component_wire_points(double x1){
    /*
    A compliment function for draw_component_wire which calculates the appropriate start and end points for the component wires
    Inputs:
        x1 - the point where the wire should start
    Output:
        x - the component's start point (the left wire's endpoint)
        y - the components endpoint (the right wire's startpoint)
    */
    return {x1+WIRE_WIDTH, x1+WIRE_WIDTH+COMPONENT_WIDTH};
}
std::pair<double, double> draw_component_wire(cairo_t* cr, double x1, double y1){
    /*
    Draws the wires that preceed and proceed a component (kind of a buffer from the circuits main wire). --COMPONENT--
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point (+ means down, - means up)
    Outputs:
        These help guide the component on where it should begin and end
        ep1 - the endpoint of the left wire
        sp1 - the start point of the right wire
    */
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_set_line_width(cr, 1);
    cairo_move_to(cr, x1, y1);
    auto [ep1, sp1] = component_wire_points(x1); //Get the endpoint of the left wire and the starting point of the right wire
    cairo_line_to(cr, ep1+0.5, y1);
    cairo_move_to(cr, sp1-0.5, y1);
    auto [ep2, ignore] = component_wire_points(sp1); //Get the endpoint of the right wire (ep2) 
    cairo_line_to(cr, ep2, y1);
    return {ep1,sp1};
}

void draw_dot(cairo_t* cr, double x, double y){
    /*
    Draws a dot, yknow.
    Inputs:
        cr - the canvas
        x - the horizontal centre point (+ means right, - means left)
        y - the vertical centre point(+ means down, - means up)
    */
    cairo_stroke(cr);
    cairo_new_sub_path(cr);
    cairo_arc(cr, x, y, 2, 0, 2 * std::numbers::pi);
    cairo_fill(cr);
}

void draw_wire(cairo_t* cr, Point from, Point to) {
    /*
    Draws a plain ol wire
    Inputs:
        cr - the canvas
        from - where are we drawing from as a coordinate (x,y)
        to - where are we going as a coordinate (x,y)
    */
    cairo_move_to(cr, from.x, from.y);
    cairo_line_to(cr, to.x, to.y);
    cairo_stroke(cr);
} 

void draw_label(cairo_t* cr, double x, double y, const std::string& name){
    /*
    Draws the component labels 
    Inputs:
        cr - the canvas
        x - the horizontal starting point (+ means right, - means left)
        y - the vertical starting point(+ means down, - means up)
        name - the name of the component
    */
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 9.0);
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_text_extents_t ext;
    cairo_text_extents(cr, name.c_str(), &ext);
    double tx = x - (ext.width / 2 + ext.x_bearing); //centres the text to the component (instead of starting the text at the centre of the component)
    cairo_move_to(cr, tx, y-5);
    cairo_show_text(cr, name.c_str());
}

void draw_circle(cairo_t* cr, double x1, double y1, double r){
    /*
    Draws a circle
    Inputs:
        cr - the canvas
        x1 - the horizontal centre point (+ means right, - means left)
        y1 - the vertical centre point(+ means down, - means up)
        r - the radius of the circle
    */
    cairo_new_sub_path(cr);
    cairo_arc(cr, x1, y1, r, 0, 2 * std::numbers::pi);
}

double draw_resistor(cairo_t* cr, double x1, double y1){
    /*
    Draws the symbol for a resistor. --/\/\--
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point(+ means down, - means up)
    Output:
        end_point+WIRE_WIDTH - this is where the component ends (WIRE_WIDTH is the wire buffer added to each component)
    */
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    double current_point = starting_point;
    const int ZIG_ZAG_WIDTH = COMPONENT_WIDTH/8;
    cairo_move_to(cr, starting_point, y1);
    const double RES_HEIGHT = COMPONENT_WIDTH/2;
    while (current_point<=end_point){ //draw a zigzag until an endpoint
        current_point += ZIG_ZAG_WIDTH;
        cairo_line_to(cr, current_point, y1-RES_HEIGHT);
        cairo_move_to(cr, current_point, y1-RES_HEIGHT);
        current_point += ZIG_ZAG_WIDTH;
        cairo_line_to(cr, current_point, y1);
        cairo_move_to(cr, current_point, y1);
        current_point += ZIG_ZAG_WIDTH;
        if (current_point <= end_point){ //only draw the down line if the component hasnt reached the endpoint
            cairo_line_to(cr, current_point, y1+RES_HEIGHT);
            cairo_move_to(cr, current_point, y1+RES_HEIGHT);
        }
    }
    return end_point + WIRE_WIDTH;
}

double draw_capacitor(cairo_t* cr, double x1, double y1){
    /*
    Draws a symbol for the capacitor. ---| |---
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point(+ means down, - means up)
    Output:
        end_point+WIRE_WIDTH+CAPACITOR_WIRE - this is where the component ends (WIRE_WIDTH is the wire buffer added to each component)
    */
    const double CAPACITOR_WIRE = 12.5; //Added more component wire to close the gap between plates
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1);
    double current_point = starting_point;
    //Draw the extra component wire width
    cairo_move_to(cr, current_point, y1);
    cairo_line_to(cr, current_point+CAPACITOR_WIRE, y1);
    cairo_move_to(cr, end_point, y1);
    cairo_line_to(cr, end_point-CAPACITOR_WIRE, y1);
    current_point += CAPACITOR_WIRE;
    end_point -= CAPACITOR_WIRE;
    const double CAP_HEIGHT = COMPONENT_WIDTH/2;
    //Draws the plates
    cairo_move_to(cr, current_point, y1);
    cairo_line_to(cr, current_point, y1-CAP_HEIGHT);
    cairo_line_to(cr, current_point, y1+CAP_HEIGHT);
    cairo_move_to(cr, end_point, y1);
    cairo_line_to(cr, end_point, y1-CAP_HEIGHT);
    cairo_line_to(cr, end_point, y1+CAP_HEIGHT);
    return end_point + WIRE_WIDTH+CAPACITOR_WIRE;
}

double draw_inductor(cairo_t* cr, double x1, double y1){
    /*
    Draws the inductor symbol. --∩∩∩∩--
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point(+ means down, - means up)
    Output:
        end_point+WIRE_WIDTH - this is where the component ends (WIRE_WIDTH is the wire buffer added to each component)
    */
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1); //Draw component buffer wires

    const double pi = std::numbers::pi;
    const int LOOPS = 4; //How many loops the inductor will go through
    const double R = COMPONENT_WIDTH / 6; //Radius of the loops
    const double s = (end_point - starting_point - 2 * R) / (LOOPS - 1); //space between loops
    const double x0 = starting_point + R;
    const double HEIGHT = COMPONENT_WIDTH / 2; //Height of the loop  

    cairo_save(cr);                 
    cairo_translate(cr, 0, y1);           
    cairo_scale(cr, 1, HEIGHT / R);       

    cairo_new_sub_path(cr);
    for (int k = 0; k < LOOPS; k++) { //big loop
        double xk = x0 + k * s; 
        cairo_arc(cr, xk, 0, R, pi, 2 * pi);                 
        if (k < LOOPS - 1) { //small loop underneath to join big loops
            cairo_arc(cr, xk + s / 2, 0, R - s / 2, 0, pi);
        }
    }
    cairo_restore(cr);            
    return end_point + WIRE_WIDTH;
}

double draw_voltage_source(cairo_t* cr, double x1, double y1){
    /*
    Draws the symbol for voltage sources. --(-+)--
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point(+ means down, - means up)
    Output:
        end_point+WIRE_WIDTH - this is where the component ends (WIRE_WIDTH is the wire buffer added to each component)
    */
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1); //draw the wire buffer
    const double RADIUS = COMPONENT_WIDTH/2; //radius of the outer circle
    double c = starting_point+RADIUS; //centre of the circle
    draw_circle(cr, c, y1, RADIUS);
    //draws the positive symbol on the right side of the circle
    double plus_s = c+5;
    cairo_move_to(cr,plus_s, y1);
    cairo_line_to(cr, plus_s+10, y1);
    cairo_move_to(cr,plus_s+5, y1);
    cairo_line_to(cr, plus_s+5, y1+5);
    cairo_move_to(cr,plus_s+5, y1);
    cairo_line_to(cr, plus_s+5, y1-5);

    //draws the negative symbol on the right side of the circle
    double neg_c = c-10;
    cairo_move_to(cr,neg_c, y1);
    cairo_line_to(cr, neg_c, y1-5);
    cairo_line_to(cr, neg_c, y1+5);
    return end_point + WIRE_WIDTH;
}

double draw_current_source(cairo_t* cr, double x1, double y1){
    /*
    Draws the symbol for current sources. --(->)--
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point(+ means down, - means up)
    Output:
        end_point+WIRE_WIDTH - this is where the component ends (WIRE_WIDTH is the wire buffer added to each component)
    */
    auto [starting_point, end_point] = draw_component_wire(cr, x1, y1); //draw the wire buffer
    const double RADIUS = COMPONENT_WIDTH/2; //radius of the outer circle
    double c = starting_point+RADIUS; //centre of the circle
    draw_circle(cr, c, y1, RADIUS);
    //Draws the arrow pointing to the right
    cairo_move_to(cr,c, y1);
    cairo_line_to(cr, c-10, y1);
    cairo_line_to(cr, c+10.25, y1);
    cairo_move_to(cr,c+10, y1);
    cairo_line_to(cr, c+5, y1-3);
    cairo_move_to(cr,c+10, y1);
    cairo_line_to(cr, c+5, y1+3);

    return end_point + WIRE_WIDTH; 
}

double draw_component(cairo_t* cr, double x1, double y1, char c1){
    /*
    Draws a component based on which one was requested
    Inputs:
        cr - the canvas
        x1 - the horizontal starting point (+ means right, - means left)
        y1 - the vertical starting point(+ means down, - means up)
        c1 - the type of component
    Output:
        end_point - this is where the component ends
    */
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
    /*
    Rotates a component depending on the direction
    Inputs:
        cr - the canvas
        start - the start of the component as a coordinate (x,y)
        dir - the direction the component is to be rotated
        type - the type of component to be drawn
        name - the name of the component
        flip - a check to see whether a component needs to flip
    Outputs:
        end - the end of the component as a coordinate (x,y)
    */
    const double pi = std::numbers::pi;
    const double LENGTH = 2 * WIRE_WIDTH + COMPONENT_WIDTH;

    //The angle which the component should move to (goes clockwise)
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

    //flip a component if required
    cairo_save(cr);
    if (flip) {
        cairo_translate(cr, end.x, end.y); 
        cairo_rotate(cr, angle + pi); 
    } else {
        cairo_translate(cr, start.x, start.y);
        cairo_rotate(cr, angle);
    }
    draw_component(cr, 0, 0, type);
    cairo_stroke(cr);
    cairo_restore(cr);


    //draw the label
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

bool try_parallel(std::vector<Block>& blocks) {
    /*
    Checks whether any parallel blocks exist and merges them appropriately if there is
    Inputs:
        blocks - a vector of the various blocks in the circuit, at this stage they will most likely be Singles
    Outputs -
        true/false - did we merge components?
    */
    for (size_t i = 0; i < blocks.size(); i++) {
        for (size_t j = i + 1; j < blocks.size(); j++) {
            const Block& a = blocks[i]; //The two components we want to check
            const Block& b = blocks[j];
            if ((a.n1 == b.n1 && a.n2 == b.n2) || (a.n1 == b.n2 && a.n2 == b.n1)) { //if both nodes are the same on both side then they are parallel
                Block merged = {Type::Parallel, a.n1, a.n2, nullptr, {}}; //merge them together and change type
                for (const Block* x : {&a, &b}) { //Fills the new block with a and b
                    if (x->branch == Type::Parallel) { //Is this branch already parallel?
                        for (const Block& child : x->children) { //copy each of its branches into the new group individually.
                            merged.children.push_back(child);
                        }
                    }
                    else {
                        merged.children.push_back(*x); //add it as one branch
                    }
                }
                //remove the original blocks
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
    /*
    Checks whether any series blocks exist (in a pair) and merges them appropriately if there is
    Inputs:
        blocks - a vector of the various blocks in the circuit, at this stage they will most likely be Singles
    Outputs -
        true/false - did we merge components?
    */
    std::vector<int> count(max_node + 1, 0);
    for (const Block& blk : blocks) { //counts the connections at each node
        count[blk.n1]++;
        count[blk.n2]++;
    }

    for (int m = 0; m <= max_node; m++) {
        if (count[m] != 2 || m == top || m == bottom){ //find a node that only has two blocks connected to it that isn't the anchor source
            continue;
        } 
        int i = -1, j = -1;
        for (size_t k = 0; k < blocks.size(); k++) { //find the two blocks at that node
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
        //find the outer end of each of the blocks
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
        //then merge them
        Block merged = {Type::Series, a_outer, b_outer, nullptr, {a, b}};
        //and erase the original
        blocks.erase(blocks.begin() + j);
        blocks.erase(blocks.begin() + i);
        blocks.push_back(merged);
        return true;
    }
    return false;
}

double block_width(const Block& b) {
    /*
    Determine the width of the blocks to predetermine the layout
    Inputs:
        b - the blocks in the circuit
    Outputs:
        w - the width of the block
    */
    const double LENGTH = 2 * WIRE_WIDTH + COMPONENT_WIDTH;
    if (b.branch == Type::Single){ 
        return LENGTH;
    } 
    double w = 0;
    for (const Block& c : b.children) {
        if (b.branch == Type::Series){
            w += block_width(c); //series blocks increase in width as more components are placed --R--C--L--
        }
        else{
            //parallel blocks are only as wide as the longest component
            /*
            --R--
            |   |
            --C--
            |   |
            --L--
            */
            w = std::max(w, block_width(c));  
        }                              
    }
    return w;
}

double block_height(const Block& b) {
    /*
    Determine the height of the blocks to predetermine the layout
    Inputs:
        b - the blocks in the circuit
    Outputs:
        h - the height of the block
    */
    const double ROW = COMPONENT_WIDTH + 30;   
    if (b.branch == Type::Single){
        return ROW;
    } 
    double h = 0;
    for (const Block& c : b.children) {
            //parallel blocks are get higher the more components you put
            /*
            --R--
            |   |
            --C--
            |   |
            --L--
            */
        if (b.branch == Type::Parallel){
            h += block_height(c);
        }
        else{
            h = std::max(h, block_height(c)); //parallel blocks are only as high as the tallest component --R--C--L--
        }
    }
    return h;
}

Block build_layout(const std::vector<std::unique_ptr<Component>>& components){
    /*
    Build the circuit layout to help draw the schematic
    Inputs:
        components - the vector of components in the circuit
    Outputs:
        blocks[0] - The circuit's layout (e.g Series{Parallel{Single, Single}})
    */
    //find the amount of nodes in the circuit
    int max_node = 0;
    for (const auto& NODE: components){
        auto [n1, n2] = NODE->get_nodes();
        max_node = std::max({max_node, n1, n2});
    }
    //find the anchor source (the circuit will be built around it)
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
    if (components[source]->type() == 'V') { //voltage source notation has pos be end and neg be start "pushing out voltage"
        start_node = n1;  
        end_node = n2;  
    } 
    else {               
        start_node = n2; //Other way for current 
        end_node = n1;
    }

    std::vector<Block> blocks;
    for (const auto& comp : components) {
        if (comp.get() == anchor.get()){ //anchor is the place we want to build from so don't add it to blocks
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
    /*
    Draws each block. Calls itself for the children of series and parallel blocks.
    Inputs:
        cr - the canvas
        b - the block
        start - the starting point as a coordinate (x,y)
        from_node - which node the drawing enters this block at
        is_last - is this the last block before returning
    Outputs:
        (x,y) - the endpoint of this block
    */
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
        if (from_node == b.n2) { //if we entered at n2 that means we are going in reverse
            std::reverse(order.begin(), order.end());
        }
        Point pos = start;
        int node = from_node;
        for (size_t k = 0; k < order.size(); k++) {
            const Block* c = order[k];
            bool last_child = is_last && (k == order.size() - 1); //only the chain's final child inherits is_last
            pos = draw_block(cr, *c, pos, node, last_child);
            if (c->n1 == node) {//the next child starts at this child's end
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
        if (y != start.y) {//the first branch sits on the main line, later ones hang below, joined by the left rail going down and the right rail coming back up
            draw_wire(cr, start, branch_start);
        }
        Point e = draw_block(cr, c, branch_start, from_node);
        draw_wire(cr, e, {right_x, y});
        if (y != start.y) {
            draw_wire(cr, {right_x, y}, {right_x, start.y});
        }
        if (y != start.y && &c != &b.children.back()) {//middle branches are t-junctions on both rails (the rail continues below)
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

const Block* last_block(const Block& b, int from_node) {
    /*
    Finds the last non-series block, this is so visualise knows whether the circuit ends in with a parallel or not.
    Inputs:
        b - the block
        from_node - what node are we drawing from
    Outputs:
        pointer to the last single or parallel block drawn

    */
    //a single or parallel block is its own last piece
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
    //walk past every child except the last to find which node the last one starts at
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

void visualise(const std::vector<std::unique_ptr<Component>>& components, const std::string& FILE_NAME){
    auto [fn,ext] = split(FILE_NAME,'.');
    const double LENGTH = 2 * WIRE_WIDTH + COMPONENT_WIDTH;
    const double ROW = COMPONENT_WIDTH + 30;
    const double MARGIN = 20;
    const double LABEL_SPACE = COMPONENT_WIDTH / 2 + 20;
    const double STUB = WIRE_WIDTH;
    const int scale = 3;

    //check if there is a source in the circuit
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

    //declare anchor source
    const auto& anchor = components[source];
    auto [n1, n2] = anchor->get_nodes();
    int start_node;
    if (anchor->type() == 'V') {
        start_node = n1;
    }
    else {
        start_node = n2;
    }

    //define the layout of the circuit
    Block root = build_layout(components);
    double lowest_branch = block_height(root) - ROW;
    double circuit_w = STUB + block_width(root);
    double circuit_h = std::max(LENGTH, lowest_branch + COMPONENT_WIDTH / 2 + 20);

    //define the starting point
    const Point ORIGIN = {MARGIN + LABEL_SPACE, MARGIN + LABEL_SPACE + LENGTH};
    double top_y = ORIGIN.y - LENGTH;
    double bottom_y = top_y + circuit_h;

    //define the schematic's dimension
    int width = static_cast<int>(ORIGIN.x + circuit_w + MARGIN);
    int height = static_cast<int>(bottom_y + MARGIN);
    cairo_surface_t* surface;
    double s = scale;
    if (ext == "svg") {
        surface = cairo_svg_surface_create(FILE_NAME.c_str(), width * s, height * s);
    }
    else if (ext == "png") {
        surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width * s, height * s);
    }
    else {
        throw std::runtime_error("Incompatible file format: " + ext + "\n Try .png or .svg");
    }

    cairo_t* cr = cairo_create(surface);
    cairo_scale(cr, s, s);
    cairo_set_source_rgb(cr, 1, 1, 1);
    cairo_paint(cr);
    cairo_set_source_rgb(cr, 0, 0, 0);
    cairo_set_line_width(cr, 1);
    //draw anchor source
    Point top = draw_rotated(cr, ORIGIN, Direction::Up, anchor->type(), anchor->get_name());

    Point a = {top.x + STUB, top.y}; //dds a short buffer away from the anchor source
    draw_wire(cr, top, a);
    Point end = draw_block(cr, root, a, start_node, true);  //draw the components

    //the wire that returns after all the blocks are drawn
    draw_wire(cr, end, {end.x, bottom_y});
    draw_wire(cr, {end.x, bottom_y}, {ORIGIN.x, bottom_y});
    if (bottom_y > ORIGIN.y) {
        draw_wire(cr, {ORIGIN.x, bottom_y}, ORIGIN);
    }

    //adds a junction dot if at the bottom right of the circuit but only if it ends in a parallel block
    const Block* last = last_block(root, start_node);
    if (last->branch == Type::Parallel) {
        double drop = block_height(*last) - block_height(last->children.back());
        draw_dot(cr, end.x, end.y + drop);
    }
    if (ext == "png") {
        cairo_surface_write_to_png(surface, FILE_NAME.c_str());
    }
    cairo_destroy(cr);
    cairo_surface_finish(surface);
    cairo_surface_destroy(surface);
}