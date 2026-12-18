/***************************************************************************
 *            python/bindings/hybrid_submodule.cpp
 *
 *  Copyright  2026  Luca Geretti
 *
 ****************************************************************************/

/*
 *  This file is part of Ariadne Hybrid.
 *
 *  Ariadne Hybrid is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  Ariadne Hybrid is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Hybrid. If not, see <https://www.gnu.org/licenses/>.
 */

/** @file python/bindings/hybrid_submodule.cpp
 *  @brief Bind hybrid objects and functions to Python.
 */

#include "hybrid/discrete_location.hpp"
#include "hybrid/hybrid_set.hpp"
#include "hybrid/hybrid_space.hpp"
#include "pybind11.hpp"

#include "function-utilities.hpp"

using namespace Ariadne;

void hybrid_submodule(pybind11::module& module) {
    pybind11::class_<DiscreteLocation> location_class(module, "DiscreteLocation");
    location_class.def(pybind11::init<>());
    location_class.def(pybind11::init<Int>());
    location_class.def(pybind11::init<StringVariable, String>());
    location_class.def("adjoin", &DiscreteLocation::adjoin);
    location_class.def("__eq__", [](const DiscreteLocation& a, const DiscreteLocation& b) { return a == b; });
    location_class.def("__ne__", [](const DiscreteLocation& a, const DiscreteLocation& b) { return a != b; });
    location_class.def("__str__", &__cstr__<DiscreteLocation>);
    location_class.def("__repr__", &__cstr__<DiscreteLocation>);

    module.def("join", (DiscreteLocation (*)(const DiscreteLocation&, const DiscreteLocation&))&join);
    module.def("are_same", &are_same);
    module.def("are_distinguishable", &are_distinguishable);
    module.def("is_restriction", &is_restriction);

    pybind11::class_<HybridSpaceInterface> space_interface_class(module, "HybridSpaceInterface");
    pybind11::class_<MonolithicHybridSpace, pybind11::bases<HybridSpaceInterface>>
        monolithic_class(module, "MonolithicHybridSpace");
    monolithic_class.def(pybind11::init<>());
    monolithic_class.def("new_location", &MonolithicHybridSpace::new_location);
    monolithic_class.def("has_location", &MonolithicHybridSpace::has_location);
    monolithic_class.def("space", [](const MonolithicHybridSpace& s, const DiscreteLocation& q) { return s[q]; });
    monolithic_class.def("__str__", &__cstr__<MonolithicHybridSpace>);
    monolithic_class.def("__repr__", &__cstr__<MonolithicHybridSpace>);

    pybind11::class_<HybridSpace> space_class(module, "HybridSpace");
    space_class.def(pybind11::init<const HybridSpaceInterface&>());
    space_class.def("has_location", &HybridSpace::has_location);
    space_class.def("space", [](const HybridSpace& s, const DiscreteLocation& q) { return s[q]; });
    space_class.def("__str__", &__cstr__<HybridSpace>);
    space_class.def("__repr__", &__cstr__<HybridSpace>);

    pybind11::class_<HybridExactBox>(module, "HybridExactBox")
        .def(pybind11::init<const DiscreteLocation&, const RealSpace&, const ExactBoxType&>())
        .def("location", [](const HybridExactBox& box) { return box.location(); })
        .def("space", [](const HybridExactBox& box) { return box.space(); })
        .def("euclidean_set", [](const HybridExactBox& box) { return box.euclidean_set(); });
    pybind11::class_<HybridRealPoint>(module, "HybridRealPoint")
        .def(pybind11::init<const DiscreteLocation&, const RealSpace&, const Point<Real>&>())
        .def("location", [](const HybridRealPoint& point) { return point.location(); })
        .def("space", [](const HybridRealPoint& point) { return point.space(); })
        .def("point", [](const HybridRealPoint& point) { return point.point(); });
    pybind11::class_<HybridApproximatePoint>(module, "HybridApproximatePoint")
        .def(pybind11::init<const DiscreteLocation&, const RealSpace&, const Point<FloatDPApproximation>&>())
        .def(pybind11::init([](const HybridRealPoint& point) { return HybridApproximatePoint(point, dp); }))
        .def("location", [](const HybridApproximatePoint& point) { return point.location(); })
        .def("space", [](const HybridApproximatePoint& point) { return point.space(); })
        .def("point", [](const HybridApproximatePoint& point) { return point.point(); });
}
