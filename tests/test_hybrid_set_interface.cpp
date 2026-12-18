/***************************************************************************
 *            tests/test_hybrid_set_interface.cpp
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
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Hybrid.  If not, see <https://www.gnu.org/licenses/>.
 */

/** @file tests/test_hybrid_set_interface.cpp
 *  @brief Verify the owning clone and Euclidean views of a hybrid set.
 */

#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

#include "hybrid/hybrid_set_interface.hpp"
#include "hybrid/hybrid_variable_boxes.hpp"

#include "ariadne-testing.hpp"

using namespace Ariadne;

namespace {

// Model a single location and use Geometry for the continuous projection.
// The hybrid predicate arguments are defined by the downstream backend.
template<class P>
class RegularBoxView : public HybridRegularSetInterface<P> {
    using CoverBox = std::conditional_t<std::is_same_v<P, EffectiveTag>, HybridExactBox, ExactBoxType>;

  protected:
    HybridVariablesBox<ExactIntervalType> _box;

  public:
    explicit RegularBoxView(HybridVariablesBox<ExactIntervalType> box) : _box(std::move(box)) {}

    Set<RealVariable> variables(DiscreteLocation loc) const override {
        if (!are_same(loc, _box.location())) {
            throw std::invalid_argument("Location is outside the fixture");
        }
        return _box.variables();
    }
    LowerKleeneanType<P> overlaps(const HybridExactBox&) const override {
        throw std::logic_error("Unexpected hybrid overlap query");
    }
    LowerKleeneanType<P> covers(const CoverBox&) const override {
        throw std::logic_error("Unexpected hybrid cover query");
    }
    LowerKleeneanType<P> separated(const HybridExactBox&) const override {
        throw std::logic_error("Unexpected hybrid separation query");
    }
    OutputStream& _write(OutputStream& os) const override { return os << _box.location(); }

  protected:
    HybridSetInterfaceBase* _clone() const override { return new RegularBoxView(*this); }
    EuclideanSetInterfaceBase* _euclidean_set(DiscreteLocation loc, RealSpace space) const override {
        if (!are_same(loc, _box.location())) {
            throw std::invalid_argument("Location is outside the fixture");
        }
        return new ExactBoxSetType(_box.euclidean_set(space));
    }
};

class TrackedValidatedView final : public RegularBoxView<ValidatedTag> {
    Nat& _destructions;

  public:
    TrackedValidatedView(const HybridVariablesBox<ExactIntervalType>& box, Nat& destructions)
        : RegularBoxView(box), _destructions(destructions) {}
    ~TrackedValidatedView() override { ++_destructions; }
};

class TrackedEuclideanBase final : public EuclideanSetInterfaceBase {
    Nat& _destructions;

  public:
    explicit TrackedEuclideanBase(Nat& destructions) : _destructions(destructions) {}
    ~TrackedEuclideanBase() override { ++_destructions; }
    TrackedEuclideanBase* clone() const override { return new TrackedEuclideanBase(*this); }
    DimensionType dimension() const override { return 1u; }
    OutputStream& _write(OutputStream& os) const override { return os << "untyped Euclidean view"; }
};

class IncompatibleView final : public RegularBoxView<EffectiveTag> {
    Nat& _destructions;

  public:
    IncompatibleView(const HybridVariablesBox<ExactIntervalType>& box, Nat& destructions)
        : RegularBoxView(box), _destructions(destructions) {}

  protected:
    HybridSetInterfaceBase* _clone() const override { return new TrackedValidatedView(_box, _destructions); }
    EuclideanSetInterfaceBase* _euclidean_set(DiscreteLocation, RealSpace) const override {
        return new TrackedEuclideanBase(_destructions);
    }
};

} // namespace

class TestHybridSetInterface : public Ariadne::Testing::ContextFixture {
  public:
    using ContextFixture::ContextFixture;

    template<class Interface>
    Void check_clone(const Interface& view, const DiscreteLocation& loc, const Set<RealVariable>& variables) {
        std::unique_ptr<Interface> clone(view.clone());
        ARIADNE_TESTING_REQUIRE(clone.get() != nullptr);
        ARIADNE_TESTING_PROVE(clone.get() != &view);
        ARIADNE_TESTING_PROVE(clone->variables(loc) == variables);
    }

    template<class Interface>
    Void check_incompatible_effective_view(const Interface& view, const DiscreteLocation& loc, const RealSpace& space,
                                           const Nat& destructions) {
        const Nat before = destructions;
        ARIADNE_TESTING_EXPECT_THROWS(std::bad_cast, std::unique_ptr<Interface>(view.clone()));
        ARIADNE_TESTING_EXPECT_EQUAL(destructions, before + 1u);
        ARIADNE_TESTING_EXPECT_THROWS(std::bad_cast, static_cast<Void>(view.euclidean_set(loc, space)));
        ARIADNE_TESTING_EXPECT_EQUAL(destructions, before + 2u);
    }

    Void test_effective_projection_and_clone() {
        const DiscreteLocation loc(1);
        const RealVariable x("x"), y("y");
        const RealSpace xy({x, y}), yx({y, x});
        const HybridVariablesBox<ExactIntervalType> box(loc, xy, ExactBoxType({
                                                                     {0,  4},
                                                                     {8, 12}
        }));
        const RegularBoxView<EffectiveTag> view(box);
        const HybridSetInterfaceBase& base = view;
        const EffectiveHybridOvertSetInterface& overt = view;
        const EffectiveHybridOpenSetInterface& open = view;
        const EffectiveHybridClosedSetInterface& closed = view;
        const EffectiveHybridRegularSetInterface& regular = view;
        const Set<RealVariable> variables{x, y};
        check_clone(base, loc, variables);
        check_clone(overt, loc, variables);
        check_clone(open, loc, variables);
        check_clone(closed, loc, variables);
        check_clone(regular, loc, variables);

        const ExactBoxType interior_yx({
            {9, 10},
            {1,  2}
        });
        const ExactBoxType exterior_yx({
            {1,  2},
            {9, 10}
        });
        ARIADNE_TESTING_EXPECT_EQUAL(base.euclidean_set(loc, yx).dimension(), 2u);
        ARIADNE_TESTING_PROVE(definitely(overt.euclidean_set(loc, yx).overlaps(interior_yx)));
        ARIADNE_TESTING_PROVE(definitely(open.euclidean_set(loc, yx).covers(interior_yx)));
        ARIADNE_TESTING_PROVE(definitely(closed.euclidean_set(loc, yx).separated(exterior_yx)));
        ARIADNE_TESTING_PROVE(definitely(regular.euclidean_set(loc, xy).covers(exterior_yx)));
        std::ostringstream actual, expected;
        actual << base;
        expected << loc;
        ARIADNE_TESTING_EXPECT_EQUAL(actual.str(), expected.str());
    }

    Void test_validated_clone() {
        const DiscreteLocation loc(1);
        const RealVariable x("x");
        const RealSpace space({x});
        const RegularBoxView<ValidatedTag> view(HybridVariablesBox<ExactIntervalType>(loc, space, ExactBoxType({
                                                                                                      {0, 1}
        })));
        const Set<RealVariable> variables{x};
        check_clone<ValidatedHybridOvertSetInterface>(view, loc, variables);
        check_clone<ValidatedHybridOpenSetInterface>(view, loc, variables);
        check_clone<ValidatedHybridClosedSetInterface>(view, loc, variables);
        check_clone<ValidatedHybridRegularSetInterface>(view, loc, variables);
    }

    Void test_incompatible_effective_results() {
        const DiscreteLocation loc(1);
        const RealSpace space({RealVariable("x")});
        const HybridVariablesBox<ExactIntervalType> box(loc, space, ExactBoxType({
                                                                        {0, 1}
        }));
        Nat destructions = 0u;
        const IncompatibleView object(box, destructions);
        check_incompatible_effective_view<EffectiveHybridOvertSetInterface>(object, loc, space, destructions);
        check_incompatible_effective_view<EffectiveHybridOpenSetInterface>(object, loc, space, destructions);
        check_incompatible_effective_view<EffectiveHybridClosedSetInterface>(object, loc, space, destructions);
        check_incompatible_effective_view<EffectiveHybridRegularSetInterface>(object, loc, space, destructions);
    }
};

int main(int argc, char** argv) {
    ARIADNE_TESTING_SUITE("test_hybrid_set_interface");
    ARIADNE_TESTING_ADD_TEST(TestHybridSetInterface, test_effective_projection_and_clone);
    ARIADNE_TESTING_ADD_TEST(TestHybridSetInterface, test_validated_clone);
    ARIADNE_TESTING_ADD_TEST(TestHybridSetInterface, test_incompatible_effective_results);
    return Ariadne::Testing::run_suite(ariadne_test_suite, argc, argv);
}
