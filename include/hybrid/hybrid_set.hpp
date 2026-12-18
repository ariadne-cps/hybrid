/***************************************************************************
 *            hybrid/hybrid_set.hpp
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

/** @file hybrid/hybrid_set.hpp
 *  @brief Sets of states spanning discrete locations and continuous spaces.
 */

#ifndef ARIADNE_HYBRID_SET_HPP
#define ARIADNE_HYBRID_SET_HPP

#include "hybrid/discrete_location.hpp"
#include "hybrid/hybrid_set.decl.hpp"
#include "labelled/labelled_set.hpp"
#include "symbolic/assignment.hpp"

namespace Ariadne {

template<>
String class_name<RealBox>();
template<>
String class_name<ExactBoxType>();
template<>
String class_name<UpperBoxType>();

//! \ingroup HybridSetSubModule
//! \brief A hybrid set defined in a single location obtained from a Euclidean set by naming variables.
template<class EBS>
/** @brief HybridBasicSet represents sets of states spanning discrete locations and continuous spaces. */
class HybridBasicSet
    : public Pair<DiscreteLocation, LabelledSet<EBS>> {
    typedef Pair<DiscreteLocation, LabelledSet<EBS>> Base;

  public:
    //! \brief The type of the Euclidean set used to describe the hybrid set.
    typedef EBS ContinuousSetType;

    /** @brief Construct or destroy an instance. */
    HybridBasicSet() : Base(DiscreteLocation(), LabelledSet<EBS>(RealSpace(), EBS())) {}
    //! \brief Construct a set in location \a loc, with variables ordered by \a spc, defined by Euclidean set \a ebs.
    HybridBasicSet(const DiscreteLocation& loc, const RealSpace& spc, const ContinuousSetType& ebs) : Base(loc, LabelledSet<EBS>(spc, ebs)) {}
    /** @brief Construct or destroy an instance. */
    HybridBasicSet(const DiscreteLocation& loc, const LabelledSet<EBS>& exbs) : Base(loc, exbs) {}
    //! \brief The location the set is contained in.
    const DiscreteLocation& location() const { return this->Base::first; }
    //! \brief A continuous set in terms of named variables in the discrete location.
    const Set<RealVariable> variables() const { return this->Base::second.space().variables(); }
    //! \brief A continuous set in terms of named variables in the discrete location.
    const LabelledSet<EBS>& continuous_set() const { return this->Base::second; }
    //! \brief The ordering of variables used to define the set.
    const RealSpace& space() const { return this->Base::second.space(); }
    //! \brief The continuous Euclidean subset.
    const ContinuousSetType& euclidean_set() const { return this->Base::second.euclidean_set(); }
    ContinuousSetType& euclidean_set() { return this->Base::second.euclidean_set(); }

    //! \brief The dimension of the continuous Euclidean subset.
    DimensionType dimension() const { return this->euclidean_set().dimension(); }

    //! \brief Test if the set is inside a union of hybrid boxes, at most one for each location.
    template<class IVL>
    decltype(auto) inside(const HybridBoxes<IVL>& hbxs) const {
        return (hbxs.has_location(this->location()))
                 /** @brief Perform the hybrid-system operation. */
                 ? this->euclidean_set().inside(hbxs.euclidean_set(this->location(), this->space()))
                 : this->euclidean_set().is_empty();
    }
    //! \brief Test if the set is inside a hybrid box. Returns true if the set is empty when the locations do not match.
    template<class IVL>
    decltype(auto) inside(const HybridBox<IVL>& hbx) const {
        return (this->location() == hbx.location()) ? this->euclidean_set().inside(hbx.euclidean_set(this->space())) : this->euclidean_set().is_empty();
    }
    //! \brief Test if the set is separated from a hybrid box. i.e. the closures are disjoint.
    template<class IVL>
    decltype(auto) separated(const HybridBox<IVL>& hbx) const {
        return (this->location() != hbx.location()) or this->euclidean_set().separated(hbx.euclidean_set(this->space()));
    }
    //! \brief Test if the set intersects the interior of a hybrid box.
    template<class IVL>
    decltype(auto) overlaps(const HybridBox<IVL>& hbx) const {
        return (this->location() == hbx.location()) and this->euclidean_set().overlaps(hbx.euclidean_set(this->space()));
    }
    //! \brief Test if interior of the set is a superset of a hybrid box. Returns true if the box is empty.
    template<class IVL>
    decltype(auto) covers(const HybridBox<IVL>& hbx) const {
        return (this->location() == hbx.location()) ? this->euclidean_set().covers(hbx.euclidean_set(this->space())) : hbx.continuous_set().is_empty();
    }
    //! \brief Test if the set is empty.
    template<class IVL>
    decltype(auto) is_empty() const {
        return this->euclidean_set().is_empty();
    }

    //! \brief A bounding box for the continuous set in the given location.
    HybridUpperBox bounding_box() const;
    //! \brief A singleton list of the bounding box.
    HybridUpperBoxes bounding_boxes() const;

    //! \brief Write to an output stream.
    friend OutputStream& operator<<(OutputStream& os, const HybridBasicSet<EBS>& hbs) {
        return os << "Hybrid" << class_name<EBS>() << "( " << hbs.location() << ", " << hbs.space() << ", " << hbs.euclidean_set() << " )";
    }
};

// NOTE: Must be out-of-function for case that EBS has no EqualityType
template<class EBS>
EqualsType<EBS> operator==(const HybridBasicSet<EBS>& hset1, const HybridBasicSet<EBS>& hset2) {
    if (hset1.location() == hset2.location()) {
        /** @brief Construct or destroy an instance. */
        ARIADNE_PRECONDITION(hset1.space() == hset2.space());
        return hset1.continuous_set() == hset2.continuous_set();
    } else {
        return false;
    }
}

//! \ingroup HybridSetSubModule
//! \brief A hybrid set defined in a single location obtained from a Euclidean set by naming variables.
template<class EDS>
/** @brief HybridDenotableSet represents sets of states spanning discrete locations and continuous spaces. */
class HybridDenotableSet
    : public Map<DiscreteLocation, LabelledSet<EDS>> {
    typedef Map<DiscreteLocation, LabelledSet<EDS>> Base;

  public:
    typedef EDS ContinuousSetType;

    //! \brief Set the continuous state set in location \a loc to \a vbx.
    Void insert(const DiscreteLocation& loc, const LabelledSet<EDS>& eset) {
        this->Map<DiscreteLocation, LabelledSet<EDS>>::insert(loc, eset);
    }
    //! \brief Set the continuous state set in location \a loc to box \a bx using \a spc to order the variables.
    Void insert(const DiscreteLocation& loc, const RealSpace& spc, const EDS& set) {
        this->insert(loc, LabelledSet<EDS>(spc, set));
    }

    //! \brief The set of discrete locations in which the set is nontrivial.
    Set<DiscreteLocation> locations() const { return this->keys(); }
    //! \brief The ordering of variables used to define the Euclidean box in location \a loc.
    const RealSpace& space(const DiscreteLocation& loc) const { return this->operator[](loc).space(); }
    //! \brief The Euclidean box in location \a loc.
    EDS const& continuous_set(const DiscreteLocation& loc) const { return this->operator[](loc).continuous_set(); }

    //! \brief The subset of \f$\mathbb{R}^n\f$ obtained by restricting to location \a loc and ordering the variables as defined by \a spc.
    EDS euclidean_set(const DiscreteLocation& loc, const RealSpace& spc) const {
        return this->operator[](loc).euclidean_set(spc);
    }

    bool has_location(const DiscreteLocation& loc) const { return this->Base::has_key(loc); }

    friend OutputStream& operator<<(OutputStream& os, const HybridDenotableSet<EDS>& hds) {
        return os << "Hybrid" << class_name<EDS>() << static_cast<const Base&>(hds);
    }
};

//! \ingroup HybridSetSubModule
//! \brief A point in a location of a hybrid space.
template<class X>
class HybridPoint
    : public HybridBasicSet<Point<X>> {
  public:
    /** @brief Construct or destroy an instance. */
    HybridPoint() : HybridBasicSet<Point<X>>() {}
    /** @brief Construct or destroy an instance. */
    HybridPoint(const DiscreteLocation& q, const RealSpace& spc, const Point<X>& pt) : HybridBasicSet<Point<X>>(q, spc, pt) {}
    HybridPoint(const DiscreteLocation& q, const Map<RealVariable, X>& val)
        : HybridBasicSet<Point<X>>(q, LabelledSet<Point<X>>(VariablesPoint<X>(val))) {}
    /** @brief Construct or destroy an instance. */
    HybridPoint(const DiscreteLocation& q, const List<Assignment<RealVariable, X>>& val);
    /** @brief Construct or destroy an instance. */
    HybridPoint(const DiscreteLocation& q, const InitializerList<Assignment<RealVariable, X>>& val);

    template<class XX>
        requires Convertible<XX, X>
    HybridPoint(HybridPoint<XX> hpt)
        : HybridPoint(hpt.location(), hpt.space(), Point<X>(hpt.euclidean_set())) {}
    template<class Y, class PR>
        requires Constructible<X, Y, PR>
    HybridPoint(HybridPoint<Y> hpt, PR pr)
        : HybridPoint(hpt.location(), hpt.space(), Point<X>(hpt.euclidean_set(), pr)) {}

    Point<X>& point() { return this->euclidean_set(); }
    const Point<X>& point() const { return this->euclidean_set(); }
    /** @brief Return the requested property or representation. */
    Map<RealVariable, X> values() const;
};

//! \ingroup HybridSetSubModule
//! \brief A box in a location of a hybrid space.
//! \details Primarily used as a basic set against which abstract set properties can be tested.
template<class IVL>
class HybridBox
    : public HybridBasicSet<Box<IVL>> {
    typedef typename IVL::UpperBoundType UB;

  public:
    explicit HybridBox(const DiscreteLocation& loc, const VariablesBox<IVL>& bx)
        : HybridBox(loc, LabelledSet<Box<IVL>>(bx)) {}
    HybridBox(const DiscreteLocation& loc, const List<VariableInterval<UB>>& bnds)
        : HybridBox(loc, _make_box(bnds)) {}
    HybridBox(const DiscreteLocation& loc, const InitializerList<VariableInterval<UB>>& bnds)
        : HybridBox(loc, List<VariableInterval<UB>>(bnds)) {}
    HybridBox(const DiscreteLocation& loc, const RealSpace& spc, const Box<IVL>& bx)
        : HybridBasicSet<Box<IVL>>(loc, spc, bx) {}
    HybridBox(const DiscreteLocation& loc, const LabelledSet<Box<IVL>>& ebx)
        : HybridBasicSet<Box<IVL>>(loc, ebx.space(), ebx.euclidean_set()) {}

    /** @brief Perform the hybrid-system operation. */
    Box<IVL> euclidean_set() const {
        return this->HybridBasicSet<Box<IVL>>::euclidean_set();
    }

    //! \brief The subset of \f$\mathbb{R}^n\f$ obtained by restricting to location \a loc and ordering the variables as defined by \a spc.
    Box<IVL> euclidean_set(const RealSpace& spc) const {
        if (spc == this->space()) {
            return this->euclidean_set();
        } else {
            return VariablesBox<IVL>(this->space(), this->euclidean_set()).euclidean_set(spc);
        }
    }

    IVL operator[](const RealVariable& v) const { return VariablesBox<IVL>(this->space(), this->euclidean_set())[v]; }

  private:
    /** @brief Perform the hybrid-system operation. */
    static LabelledSet<Box<IVL>> _make_box(const List<VariableInterval<UB>>& bnds) {
        /** @brief Perform the hybrid-system operation. */
        RealSpace spc;
        Box<IVL> bx(bnds.size());
        for (SizeType i = 0; i != bnds.size(); ++i) {
            /** @brief Perform the hybrid-system operation. */
            spc.append(bnds[i].variable());
            /** @brief Perform the hybrid-system operation. */
            bx[i] = bnds[i].interval();
        }
        return LabelledSet<Box<IVL>>(spc, bx);
    }
};

//! \ingroup HybridSetSubModule
//! \brief A collection of boxes, one in each location of a hybrid space.
//! \details Primarily used to represent bounds for a compact hybrid set.
template<class IVL>
class HybridBoxes
    : public HybridDenotableSet<Box<IVL>> {
    typedef HybridDenotableSet<Box<IVL>> Base;

  public:
    //! \brief Set the continuous state set in location \a loc to \a vbx.
    Void insert(const HybridBox<IVL>& hbx) {
        this->Base::insert(hbx.location(), LabelledSet<Box<IVL>>(hbx.space(), hbx.euclidean_set()));
    }
    //! \brief Set the continuous state set in location \a loc to \a vbx.
    Void insert(const DiscreteLocation& loc, const LabelledSet<Box<IVL>>& bx) {
        this->Base::insert(loc, bx);
    }
    //! \brief Set the continuous state set in location \a loc to box \a bx using \a spc to order the variables.
    Void insert(const DiscreteLocation& loc, const RealSpace& spc, const Box<IVL>& bx) {
        this->Base::insert(loc, LabelledSet<Box<IVL>>(spc, bx));
    }

    bool has_location(const DiscreteLocation& loc) const { return this->Base::has_key(loc); }

    //! \brief The set of discrete locations in which the set is nontrivial.
    Set<DiscreteLocation> locations() const { return this->Base::keys(); }
    //! \brief The ordering of variables used to define the Euclidean box in location \a loc.
    const RealSpace& space(const DiscreteLocation& loc) const {
        return this->Base::operator[](loc).space();
    }
    /** @brief Perform the hybrid-system operation. */
    const Box<IVL>& euclidean_set(const DiscreteLocation& loc) const {
        return this->Base::operator[](loc).euclidean_set();
    }

    //! \brief The subset of \f$\mathbb{R}^V\f$ obtained by restricting to location \a loc.
    const LabelledSet<Box<IVL>>& continuous_set(const DiscreteLocation& loc) const {
        return this->Base::operator[](loc);
    }
    //! \brief The box in Euclidean space \f$\mathbb{R}^n\f$ obtained by restricting to location \a loc and ordering the variables as defined by \a spc.
    const Box<IVL> euclidean_set(const DiscreteLocation& loc, const RealSpace& spc) const {
        return this->Base::operator[](loc).euclidean_set(spc);
    }
};

/** @brief Perform the hybrid-system operation. */
template<class EBS>
HybridUpperBox HybridBasicSet<EBS>::bounding_box() const {
    return HybridUpperBox(this->location(), this->space(), this->euclidean_set().bounding_box());
}

/** @brief Perform the hybrid-system operation. */
template<class EBS>
HybridUpperBoxes HybridBasicSet<EBS>::bounding_boxes() const {
    /** @brief Perform the hybrid-system operation. */
    HybridUpperBoxes res;
    res.insert(this->location(), this->space(), this->euclidean_set().bounding_box());
    return res;
}

template<class X>
HybridPoint<X>::HybridPoint(const DiscreteLocation& q, const List<Assignment<RealVariable, X>>& x)
    : HybridBasicSet<Point<X>>(q, left_hand_sides(x), Point<X>(x.size(), [&x](SizeType i) { return x[i].right_hand_side(); })) {
}

template<class X>
HybridPoint<X>::HybridPoint(const DiscreteLocation& q, const InitializerList<Assignment<RealVariable, X>>& x)
    : HybridPoint<X>(q, List<Assignment<RealVariable, X>>(x)) {
}

template<class X>
Map<RealVariable, X> HybridPoint<X>::values() const {
    Map<RealVariable, X> r;
    for (SizeType i = 0; i != this->space().dimension(); ++i) {
        r.insert(this->space()[i], this->point()[i]);
    }
    return r;
}

/** @brief Form a certified inner approximation, preserving location and coordinate order. */
HybridExactBox under_approximation(const HybridRealBox& box);
/** @brief Form a certified outer approximation, preserving location and coordinate order. */
HybridExactBox over_approximation(const HybridRealBox& box);

} // namespace Ariadne

#endif
