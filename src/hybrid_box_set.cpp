/***************************************************************************
 *            hybrid/hybrid_box_set.cpp
 *
 *  Copyright  2008-20  Pieter Collins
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
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Hybrid.  If not, see <https://www.gnu.org/licenses/>.
 */

/** @file src/hybrid_box_set.cpp
 *  @brief Implement sets of hybrid states.
 */

#include "hybrid/hybrid_box_set.hpp"

#include "numeric/casts.hpp"

namespace Ariadne {

template<>
String class_name<Box<RealInterval>>() { return "RealBox"; }
template<>
String class_name<ExactBoxType>() { return "ExactFloatDPBox"; }
template<>
String class_name<UpperBoxType>() { return "UpperFloatDPBox"; }

HybridExactBox under_approximation(const HybridRealBox& hbx) {
    return HybridExactBox(hbx.location(), hbx.space(), cast_exact_box(LowerBoxType(hbx.euclidean_set(), dp)));
}

HybridExactBox over_approximation(const HybridRealBox& hbx) {
    return HybridExactBox(hbx.location(), hbx.space(), cast_exact_box(UpperBoxType(hbx.euclidean_set(), dp)));
}

HybridSetInterfaceBase* HybridBoxSet::_clone() const {
    return new HybridBoxSet(*this);
}
Set<DiscreteLocation> HybridBoxSet::locations() const {
    return {this->HybridVariablesBox<RealInterval>::location()};
}
Set<RealVariable> HybridBoxSet::variables(DiscreteLocation) const {
    return this->HybridVariablesBox<RealInterval>::variables();
}
RealBox HybridBoxSet::euclidean_set(DiscreteLocation loc, RealSpace spc) const {
    ARIADNE_PRECONDITION(this->location() == loc);
    return this->HybridVariablesBox<RealInterval>::euclidean_set(spc);
}
RealSpace HybridBoxSet::space() const {
    return RealSpace(make_list(this->HybridVariablesBox<RealInterval>::variables()));
}
RealSpace HybridBoxSet::space(DiscreteLocation loc) const {
    static_cast<void>(loc);
    ARIADNE_PRECONDITION(this->location() == loc);
    return RealSpace(make_list(this->HybridVariablesBox<RealInterval>::variables()));
}
EuclideanSetInterfaceBase* HybridBoxSet::_euclidean_set(DiscreteLocation loc, RealSpace spc) const {
    // The existing RealBoxSet adapter supplies every effective set view.
    return new RealBoxSet(this->euclidean_set(loc, spc));
}

using DyadicBox = Box<Interval<Dyadic>>;

LowerKleenean HybridBoxSet::is_empty() const {
    return this->euclidean_set(this->space()).is_empty();
}
LowerKleenean HybridBoxSet::inside(const HybridExactBoxes& hbxs) const {
    const DiscreteLocation& loc = this->location();
    if (hbxs.has_location(loc)) {
        const RealSpace& spc = hbxs.space(loc);
        return this->euclidean_set(spc).inside(static_cast<DyadicBox>(hbxs.euclidean_set(loc)));
    } else {
        return this->is_empty();
    }
}
LowerKleenean HybridBoxSet::inside(const HybridExactBox& hbx) const {
    return (hbx.location() == this->location() and this->euclidean_set(hbx.space()).inside(static_cast<DyadicBox>(hbx.euclidean_set()))) or this->is_empty();
}
LowerKleenean HybridBoxSet::overlaps(const HybridExactBox& hbx) const {
    return this->location() == hbx.location() and this->euclidean_set(hbx.space()).overlaps(static_cast<DyadicBox>(hbx.euclidean_set()));
}
LowerKleenean HybridBoxSet::separated(const HybridExactBox& hbx) const {
    return this->location() != hbx.location() or this->euclidean_set(hbx.space()).separated(static_cast<DyadicBox>(hbx.euclidean_set()));
}
LowerKleenean HybridBoxSet::covers(const HybridExactBox& hbx) const {
    return (this->location() == hbx.location() and this->euclidean_set(hbx.space()).covers(static_cast<DyadicBox>(hbx.euclidean_set()))) or hbx.euclidean_set().is_empty();
}

HybridUpperBoxes HybridBoxSet::bounding_box() const {
    const DiscreteLocation& loc = this->location();
    RealSpace spc(this->space());
    RealBox bx = this->euclidean_set(spc);
    UpperBoxType bbx(bx, dp);
    HybridUpperBoxes res;
    ExactBoxType exbbx = cast_exact_box(bbx);
    res.insert(loc, spc, exbbx);
    return res;
}

OutputStream& HybridBoxSet::_write(OutputStream& os) const {
    return os << static_cast<const HybridVariablesBox<RealInterval>&>(*this);
}
} // namespace Ariadne
