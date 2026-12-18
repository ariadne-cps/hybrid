/***************************************************************************
 *            tests/test_hybrid_variable_boxes.cpp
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

/** @file tests/test_hybrid_variable_boxes.cpp
 *  @brief Verify location-indexed boxes and their continuous variable ordering.
 */

#include "hybrid/hybrid_variable_boxes.hpp"

#include "ariadne-testing.hpp"

using namespace Ariadne;

class TestHybridVariableBoxes : public Ariadne::Testing::ContextFixture {
  public:
    using ContextFixture::ContextFixture;
    using LocatedBox = HybridVariablesBox<ExactIntervalType>;
    using Family = HybridVariablesBoxes<ExactIntervalType>;

    Void test_coordinate_order() {
        const DiscreteLocation q(1);
        const RealVariable x("x"), y("y");
        const RealSpace xy({x, y}), yx({y, x});
        const ExactBoxType original({
            {0, 1},
            {2, 4}
        });
        const ExactBoxType reordered({
            {2, 4},
            {0, 1}
        });
        const LocatedBox box(q, xy, original);

        ARIADNE_TESTING_PROVE(are_same(box.location(), q));
        const Set<RealVariable> variables{x, y};
        ARIADNE_TESTING_PROVE(box.variables() == variables);
        ARIADNE_TESTING_PROVE(box.continuous_set()[x] == original[0]);
        ARIADNE_TESTING_PROVE(box.continuous_set()[y] == original[1]);
        ARIADNE_TESTING_PROVE(box.euclidean_set(yx) == reordered);

        const LocatedBox from_named_box(q, box.continuous_set());
        ARIADNE_TESTING_PROVE(from_named_box.euclidean_set(xy) == original);
    }

    Void test_location_families() {
        const DiscreteLocation q1(1), q2(2);
        const RealVariable x("x"), y("y");
        const RealSpace x_space({x}), xy_space({x, y});
        const ExactBoxType one_dimensional({
            {0, 1}
        });
        const ExactBoxType two_dimensional({
            {2, 4},
            {5, 6}
        });
        const LocatedBox first(q1, x_space, one_dimensional);
        const LocatedBox second(q2, xy_space, two_dimensional);
        const Set<DiscreteLocation> locations{q1, q2};

        const Family shared(locations, first.continuous_set());
        ARIADNE_TESTING_PROVE(shared.locations() == locations);
        ARIADNE_TESTING_PROVE(shared.euclidean_set(q1, x_space) == one_dimensional);
        ARIADNE_TESTING_PROVE(shared.euclidean_set(q2, x_space) == one_dimensional);

        const Family per_location(List<LocatedBox>{first, second});
        ARIADNE_TESTING_PROVE(per_location.locations() == locations);
        ARIADNE_TESTING_PROVE(per_location.variables(q1) == first.variables());
        ARIADNE_TESTING_PROVE(per_location.variables(q2) == second.variables());
        ARIADNE_TESTING_PROVE(per_location.euclidean_set(q1, x_space) == one_dimensional);
        ARIADNE_TESTING_PROVE(per_location.euclidean_set(q2, xy_space) == two_dimensional);

        Family appended;
        ARIADNE_TESTING_PROVE(appended.locations().empty());
        appended.adjoin(first).adjoin(second);
        ARIADNE_TESTING_PROVE(appended.locations() == locations);
        ARIADNE_TESTING_PROVE(appended.euclidean_set(q1, x_space) == one_dimensional);
        ARIADNE_TESTING_PROVE(appended.euclidean_set(q2, xy_space) == two_dimensional);
    }
};

int main(int argc, char** argv) {
    ARIADNE_TESTING_SUITE("test_hybrid_variable_boxes");
    ARIADNE_TESTING_ADD_TEST(TestHybridVariableBoxes, test_coordinate_order);
    ARIADNE_TESTING_ADD_TEST(TestHybridVariableBoxes, test_location_families);
    return Ariadne::Testing::run_suite(ariadne_test_suite, argc, argv);
}
