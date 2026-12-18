/***************************************************************************
 *            hybrid/hybrid_box_set.hpp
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

/** @file hybrid/hybrid_box_set.hpp
 *  @brief Symbolic effective hybrid boxes.
 */

#ifndef ARIADNE_HYBRID_BOX_SET_HPP
#define ARIADNE_HYBRID_BOX_SET_HPP

#include "hybrid/hybrid_set_interface.hpp"
#include "hybrid/hybrid_variable_boxes.hpp"

namespace Ariadne {

/** @brief HybridBoxSet implements an effective box in one discrete location. */
class HybridBoxSet
    : public virtual EffectiveHybridSetInterface,
      public HybridVariablesBox<RealInterval> {
  public:
    using HybridVariablesBox<RealInterval>::HybridVariablesBox;
    using HybridVariablesBox<RealInterval>::variables;
    using HybridVariablesBox<RealInterval>::euclidean_set;

    /** @brief Perform the hybrid-system operation. */
    RealBox euclidean_set(DiscreteLocation, RealSpace) const;
    /** @brief Return the requested property or representation. */
    virtual Set<DiscreteLocation> locations() const override;
    /** @brief Return the requested property or representation. */
    virtual Set<RealVariable> variables(DiscreteLocation) const override;
    /** @brief Return the requested property or representation. */
    RealSpace space() const;
    /** @brief Return the requested property or representation. */
    virtual RealSpace space(DiscreteLocation) const;
    /** @brief Return the requested property or representation. */
    virtual LowerKleenean is_empty() const;

    /** @brief Perform the hybrid-system operation. */
    virtual LowerKleenean overlaps(const HybridExactBox& bx) const override;
    /** @brief Perform the hybrid-system operation. */
    virtual LowerKleenean separated(const HybridExactBox& bx) const override;
    /** @brief Perform the hybrid-system operation. */
    virtual LowerKleenean covers(const HybridExactBox& bx) const override;
    /** @brief Perform the hybrid-system operation. */
    virtual LowerKleenean inside(const HybridExactBox& bx) const;
    //    virtual HybridUpperBox bounding_box() const;

    /** @brief Perform the hybrid-system operation. */
    virtual LowerKleenean inside(const HybridExactBoxes& bx) const override;
    /** @brief Perform the hybrid-system operation. */
    virtual HybridUpperBoxes bounding_box() const override;

    /** @brief Perform the hybrid-system operation. */
    virtual OutputStream& _write(OutputStream& os) const override;

  private:
    // Return the exact interface pointer type to avoid covariant-return
    // adjustment across the virtual-inheritance hierarchy on MSVC.
    /** @brief Perform the hybrid-system operation. */
    virtual HybridSetInterfaceBase* _clone() const override;
    /** @brief Perform the hybrid-system operation. */
    virtual EuclideanSetInterfaceBase* _euclidean_set(DiscreteLocation, RealSpace) const override;
};

/** @brief HybridBoxesSet stores one real variable box per discrete location. */
class HybridBoxesSet
    // TODO: Support
    : public HybridVariablesBoxes<RealInterval> {
  public:
    using HybridVariablesBoxes<RealInterval>::HybridVariablesBoxes;
};

} // namespace Ariadne

#endif
