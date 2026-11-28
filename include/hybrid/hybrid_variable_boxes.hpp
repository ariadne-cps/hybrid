/***************************************************************************
 *            hybrid/hybrid_variable_boxes.hpp
 *
 *  Copyright  2008-26  Pieter Collins, Luca Geretti
 *
 ****************************************************************************/

/** @file hybrid/hybrid_variable_boxes.hpp
 *  @brief Location-indexed variable boxes independent of concrete set backends.
 */

#ifndef ARIADNE_HYBRID_VARIABLE_BOXES_HPP
#define ARIADNE_HYBRID_VARIABLE_BOXES_HPP

#include "geometry/box.hpp"
#include "hybrid/discrete_location.hpp"
#include "symbolic/space.hpp"
#include "symbolic/variable_domains.hpp"
#include "utility/container.hpp"

namespace Ariadne {

//! \ingroup HybridSetSubModule
//! \brief A hybrid set defined by a box in a single location.
//! \details Does not assume a canonical order of the real variables.
template<class IVL>
class HybridVariablesBox
    : public Pair<DiscreteLocation, VariablesBox<IVL>> {
    typedef Pair<DiscreteLocation, VariablesBox<IVL>> Base;

  public:
    HybridVariablesBox(const DiscreteLocation& loc, const VariablesBox<IVL>& bx)
        : Base(loc, bx) {}
    HybridVariablesBox(const DiscreteLocation& loc, const RealSpace& spc, const Box<IVL>& bx)
        : Base(loc, VariablesBox<IVL>(spc, bx)) {}

    //! \brief The location in which the box is defined.
    DiscreteLocation location() const { return this->Base::first; }
    //! \brief The location in which the box is defined.
    const VariablesBox<IVL>& continuous_set() const { return this->Base::second; }
    //! \brief The active variables in the location \a loc.
    Set<RealVariable> variables() const { return this->Base::second.variables(); }
    //! \brief The subset of \f$\mathbb{R}^n\f$ obtained by ordering the variables as defined by \a spc.
    Box<IVL> euclidean_set(const RealSpace& spc) const { return this->second.euclidean_set(spc); }
};

//! \ingroup HybridSetSubModule
//! \brief A hybrid set defined by a box in each of a set of locations.
//! \details Does not assume a canonical order of the real variables.
template<class IVL>
class HybridVariablesBoxes
    : public Map<DiscreteLocation, VariablesBox<IVL>> {
    typedef Map<DiscreteLocation, VariablesBox<IVL>> Base;

  public:
    /** @brief Construct or destroy an instance. */
    HybridVariablesBoxes() : Base() {}
    /** @brief Construct or destroy an instance. */
    HybridVariablesBoxes(Set<DiscreteLocation> locs, const VariablesBox<IVL>& box) {
        for (auto loc: locs) {
            this->Base::insert(loc, box);
        }
    }
    /** @brief Construct or destroy an instance. */
    HybridVariablesBoxes(const List<HybridVariablesBox<IVL>>& hboxes) {
        for (auto hbox: hboxes) {
            this->adjoin(hbox);
        }
    }

    /** @brief Perform the hybrid-system operation. */
    HybridVariablesBoxes<IVL>& adjoin(const HybridVariablesBox<IVL>& hbox) {
        this->Base::insert(hbox.location(), hbox.continuous_set());
        return *this;
    }

    //! \brief The location in which the box is defined.
    Set<DiscreteLocation> locations() const { return this->Base::keys(); }
    //! \brief The location in which the box is defined.
    const VariablesBox<IVL>& continuous_set(DiscreteLocation loc) const { return (*this)[loc]; }
    //! \brief The active variables in the location \a loc.
    Set<RealVariable> variables(DiscreteLocation loc) const { return this->continuous_set(loc).variables(); }
    //! \brief The subset of \f$\mathbb{R}^n\f$ obtained by ordering the variables as defined by \a spc.
    Box<IVL> euclidean_set(DiscreteLocation loc, const RealSpace& spc) const { return this->continuous_set(loc).euclidean_set(spc); }
};

} // namespace Ariadne

#endif // ARIADNE_HYBRID_VARIABLE_BOXES_HPP
