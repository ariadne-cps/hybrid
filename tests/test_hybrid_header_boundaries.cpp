/***************************************************************************
 *            tests/test_hybrid_header_boundaries.cpp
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

/** @file tests/test_hybrid_header_boundaries.cpp
 *  @brief Prevent symbolic Hybrid interfaces from importing concrete backends.
 */

// Standalone variable-box primitives must not pull concrete Expression Set into Hybrid.
#include "hybrid/hybrid_variable_boxes.hpp"

#ifdef ARIADNE_EXPRESSION_SET_HPP
#error Generic Hybrid variable boxes must not import Expression Set
#endif

#include <type_traits>
static_assert(std::is_constructible_v<Ariadne::HybridVariablesBox<Ariadne::RealInterval>,
                                      const Ariadne::DiscreteLocation&,
                                      const Ariadne::VariablesBox<Ariadne::RealInterval>&>);
static_assert(std::is_default_constructible_v<Ariadne::HybridVariablesBoxes<Ariadne::RealInterval>>);
static_assert(std::is_constructible_v<Ariadne::HybridVariablesBox<Ariadne::ExactIntervalType>,
                                      const Ariadne::DiscreteLocation&,
                                      const Ariadne::RealSpace&,
                                      const Ariadne::ExactBoxType&>);

// The polymorphic Hybrid set interface only needs geometry-level set APIs.
#include "hybrid/hybrid_set_interface.hpp"

#ifdef ARIADNE_EXPRESSION_SET_HPP
#error Hybrid set interface must not import expression-set/expression_set.hpp
#endif
#ifdef ARIADNE_GRID_HPP
#error Hybrid set interface must not import concrete paving/grid.hpp
#endif


#include "ariadne-hybrid.hpp"

#ifdef ARIADNE_EXPRESSION_SET_HPP
#error Hybrid umbrella must not include Expression Set
#endif
#ifdef ARIADNE_ARIADNE_LABELLED_HPP
#error Hybrid umbrella must not include Labelled
#endif
#ifdef ARIADNE_ARIADNE_DRAWING_HPP
#error Hybrid umbrella must not include Drawing
#endif

static_assert(std::is_abstract_v<Ariadne::HybridSetInterfaceBase>);
static_assert(std::is_abstract_v<Ariadne::EffectiveHybridSetInterface>);
static_assert(std::is_abstract_v<Ariadne::ValidatedHybridSetInterface>);

int main() { return 0; }
