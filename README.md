# stampsim
A python library that simulates circuits using a fast C++ core. It can solve for both DC and transient component behaviours using Modified Nodal Analysis. It can also draw the circuit as a simple schematic (.png or .svg).

## Features
- **DC Analysis:** resistors, capacitors, inductors, voltage and current sources
- **Transient Analysis:** View capacitor and inductor under transient behaviour
- **Schematic:** Using the `visualise()` function; view your circuit in either a .PNG or .SVG format with automatic branching

## Installation
`pip install stampsim`\
\
Note: prebuilt wheels are only supported for Linux and macOS systems. 
For Windows (or if you prefer it) you need to build it from source with CMake, a C++20 compiler and Cairo (what is used to paint schematics)
```
git clone https://github.com/twithanage06/stampsim
cd stampsim
pip install .
```

## Conventions
- Node 0 is always ground and every circuit must have a path back to it
- Voltage sources are added as (name, plus, minus, volts) meaning the first node is positive
- Current sources are added as (name, from_node, to_node, amps) meaning current flows from the first node to the second through the source
- Currents are positive when flowing from the first node to the second node you gave when adding the component. A negative value means it flows the other way.
- When the source is delivering power, the current in a voltage source is positive (leaves the + terminal)

## Functions
|Method|Description|
| :---: | :--- |
|`add_resistor(name, n1, n2, ohms)`|Adds a resistor to the current circuit between node `n1` to node `n2` with a value of `ohms`|
|`add_capacitor(name, n1, n2, farads)`|Adds a capacitor to the current circuit between node `n1` to node `n2` with a value of `farads`|
|`add_inductor(name, n1, n2, henries)`|Adds an inductor to the current circuit between node `n1` to node `n2` with a value of `henries`|
| `add_voltage_source(name, plus, minus, volts)` |Adds a voltage source with its + terminal at node `plus` and its − terminal at node `minus`, holding them `volts` apart|
| `add_voltage_source(name, from_node, to_node, amps)` |Adds a current source pushing current from the node `from_node` to `to_node` with a value of `amps`|
|`solve()`|Run a DC analysis|
|`transient(t_end, dt)`|Simulate transient behaviour from time = 0 to time = `t_end` with steps of `dt`|
|`voltage(name) / voltage(name, t)`|Gets voltage across a component at time = `t`|
|`current(name) / current(name, t)`|Gets current across a component at time = `t`|
|`get_voltage_history(name) / get_current_history(name)`| gets the current/voltage history for a component during transient analysis|
|`times`|List of the time points generated in the last transient run|
|`get_components()`|Get the components list (NEED for `visualise()`|
|`visualise(components, filename)`|Draws a circuit schematic into a `.png` or `.svg` with the name `filename`|

## Steps
1. Import `stampsim`
2. Create a circuit - `c = stampsim.Circuit()`
3. Add all the compoenents (see examples)
4. Either `solve()` for DC or `transient(t_end, dt)` for transient behaviour
5. (Optional) Visualise using `visualise(c.get_components(), "filename.extension")`
 
## Examples
### DC Voltage Divider
```
import stampsim

c = stampsim.Circuit()
c.add_voltage_source("V1", plus=1, minus=0, volts=5)
c.add_resistor("R1", 1, 2, ohms=1000)
c.add_resistor("R2", 2, 0, ohms=1000)

c.solve()
c.visualise(c.get_components(), "dc_divider.svg")
print(c.voltage("R2")) #2.5
print(c.current("R1")) #0.0025
```
![DC Divider example](https://raw.githubusercontent.com/twithanage06/stampsim/main/imgs/voltage_divider.svg)
### RC Circuit Charging (Transient Behaviour)
```
import stampsim
import matplotlib.pyplot as plt

c = stampsim.Circuit()
c.add_voltage_source("V1", plus=1, minus=0, volts=5)
c.add_resistor("R1", 1, 2, ohms=1000)
c.add_capacitor("C1", 2, 0, farads=1e-6)

c.transient(t_end=0.005, dt=1e-5)
plt.plot(c.times, c.voltages("C1"))
plt.xlabel("time (s)")
plt.ylabel("capacitor voltage (V)")
plt.show()
```

## Under the Hood
Each of the components add their contribution in the form of a "stamp" to the system G · x = I where x is the unknown node voltages (and currents for voltage sources and inductors). The system is then solved using Gaussian elimination and partial pivoting.

For transient analysis, capacitors and inductors are replaced at each time step by Backward Euler companion models, a conductance of C/dt plus a current source for capacitors, and a L/dt term in the inductor's own equation.

The schematic layout reduces the circuit into a tree of series and parallel groups, measures each group, then draws the tree recursively with Cairo.

## Limitations
- DC sources only (no sine waves or pulses yet)
- Backward Euler is first order, so use a dt of about 1/100 of the circuit's time constant
- Schematics can only be drawn for series-parallel circuits (not bridges)
- The circuit must contain at least one source

## Using it from C++
The core is a plain C++ library. See `examples/main.cpp`, then build with:
```
cmake -B build
cmake --build build
./build/circuits
```

## License
MIT
