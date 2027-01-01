#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/stl/filesystem.h>
#include <filesystem>
#include "components.hpp"
#include "visualise.hpp"

namespace py = pybind11;

PYBIND11_MODULE(_core, m) {
    m.doc() = "Circuit simulator: DC and transient analysis with schematic drawing";

    py::class_<Circuit>(m, "Circuit")
        .def(py::init<>())

        .def("add_resistor", &Circuit::add_resistor,
             py::arg("name"), py::arg("n1"), py::arg("n2"), py::arg("ohms"))
        .def("add_capacitor", &Circuit::add_capacitor,
             py::arg("name"), py::arg("n1"), py::arg("n2"), py::arg("farads"))
        .def("add_inductor", &Circuit::add_inductor,
             py::arg("name"), py::arg("n1"), py::arg("n2"), py::arg("henries"))
        .def("add_voltage_source", &Circuit::add_voltage_source,
             py::arg("name"), py::arg("plus"), py::arg("minus"), py::arg("volts"))
        .def("add_current_source", &Circuit::add_current_source,
             py::arg("name"), py::arg("from_node"), py::arg("to_node"), py::arg("amps"))

        .def("solve", &Circuit::solve)
        .def("transient", &Circuit::transient, py::arg("t_end"), py::arg("dt"))

        .def("voltage",
             py::overload_cast<const std::string&>(&Circuit::get_voltage),
             py::arg("name"))
        .def("voltage",
             py::overload_cast<const std::string&, double>(&Circuit::get_voltage),
             py::arg("name"), py::arg("t"))
        .def("current",
             py::overload_cast<const std::string&>(&Circuit::get_current),
             py::arg("name"))
        .def("current",
             py::overload_cast<const std::string&, double>(&Circuit::get_current),
             py::arg("name"), py::arg("t"))

        .def("visualise",
             [](const Circuit& c, const std::filesystem::path& filename) {
                 visualise(c.get_components(), filename.string());
                 return std::filesystem::absolute(filename).string();
             },
             py::arg("filename") = "circuit.png")
             .def_property_readonly("times", &Circuit::get_times)
        .def("voltages", &Circuit::get_voltage_history, py::arg("name"))
        .def("currents", &Circuit::get_current_history, py::arg("name"));
}