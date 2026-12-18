/***************************************************************************
 *            tests/test_value.cpp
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

/** @file tests/test_value.cpp
 *  @brief Verify generic located values and hybrid lazy families.
 */

#include <sstream>
#include <string>

#include "hybrid/value.hpp"

#include "ariadne-testing.hpp"

using namespace Ariadne;

class TestHybridValue : public Ariadne::Testing::ContextFixture {
  public:
    using ContextFixture::ContextFixture;

    Void test_located() {
        const DiscreteLocation q(1);
        Located<std::string> item(q, "content");
        const auto& read_only = item;
        ARIADNE_TESTING_PROVE(read_only.location() == q);
        ARIADNE_TESTING_EXPECT_EQUAL(read_only.value(), std::string("content"));
        item.value() = "updated";
        ARIADNE_TESTING_EXPECT_EQUAL(read_only.value(), std::string("updated"));
    }

    Void test_explicit_family() {
        const DiscreteLocation q1(1);
        const DiscreteLocation q2(2);
        Hybrid<int> items;
        items.insert(q1, 17);
        ARIADNE_TESTING_PROVE(items.has_location(q1));
        ARIADNE_TESTING_PROVE(not items.has_location(q2));
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, items.insert(q1, 23));
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, static_cast<Void>(items[q2]));
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, static_cast<Void>(items.space()));
        ARIADNE_TESTING_EXPECT_EQUAL(items[q1], 17);
        ARIADNE_TESTING_EXPECT_EQUAL(items.size(), 1u);
    }

    Void test_lazy_insertion() {
        const DiscreteLocation inserted(1), pending(2), unknown(3);
        MonolithicHybridSpace spaces;
        const RealSpace space({RealVariable("x")});
        spaces.new_location(inserted, space);
        spaces.new_location(pending, space);
        const HybridSpace declared_space(spaces);
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, Hybrid<int>(declared_space, {}));

        Nat factory_calls = 0u;
        Hybrid<int> family(declared_space, [&](const DiscreteLocation&, const RealSpace&) {
            ++factory_calls;
            return 0;
        });
        family.insert(inserted, 17);
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, family.insert(unknown, 42));
        ARIADNE_TESTING_REQUIRE(family.find(inserted) != family.end());
        family.find(inserted)->second = 23;
        ARIADNE_TESTING_PROVE(family.begin() == family.find(inserted));
        const auto& read_only = family;
        ARIADNE_TESTING_PROVE(read_only.find(pending) == read_only.end());
        ARIADNE_TESTING_REQUIRE(read_only.begin() != read_only.end());
        ARIADNE_TESTING_PROVE(are_same(read_only.begin()->first, inserted));
        ARIADNE_TESTING_EXPECT_EQUAL(read_only.begin()->second, 23);
        const auto locations = read_only.materialized_locations();
        ARIADNE_TESTING_EXPECT_EQUAL(locations.size(), 1u);
        ARIADNE_TESTING_PROVE(locations.contains(inserted));
        std::ostringstream actual, expected;
        actual << read_only;
        expected << Map<DiscreteLocation, int>{
            {inserted, 23}
        };
        ARIADNE_TESTING_EXPECT_EQUAL(actual.str(), expected.str());
        ARIADNE_TESTING_EXPECT_EQUAL(factory_calls, 0u);
    }

    Void test_location_selection() {
        const DiscreteLocation q1(1), q2(2);
        const RealVariable x("x"), y("y");
        const RealSpace space({x, y});
        Located<int> located(q1, 17);
        Nat callbacks = 0u;
        with_location(located, space, [&](const RealSpace& selected, const int& value) {
            ARIADNE_TESTING_PROVE(selected == space);
            ARIADNE_TESTING_EXPECT_EQUAL(value, 17);
            ++callbacks;
        });
        ARIADNE_TESTING_EXPECT_EQUAL(callbacks, 1u);

        MonolithicHybridSpace spaces;
        spaces.new_location(q1, space);
        spaces.new_location(q2, space);
        Nat materializations = 0u;
        Hybrid<int> family(HybridSpace(spaces),
                           [&](const DiscreteLocation&, const RealSpace& sp) {
                               ++materializations;
                               return static_cast<int>(sp.dimension());
                           });
        family[q1] = 23;
        ARIADNE_TESTING_EXPECT_EQUAL(materializations, 1u);
        const Hybrid<int>& read_only = family;
        const auto check_value = [&](const RealSpace& selected, const int& value) {
            ARIADNE_TESTING_PROVE(selected == space);
            ARIADNE_TESTING_EXPECT_EQUAL(value, 23);
            ++callbacks;
        };
        with_location(read_only, q1, check_value);
        with_location(read_only, q1, space, check_value);
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, with_location(read_only, q2, check_value));
        ARIADNE_TESTING_EXPECT_THROWS(std::runtime_error, with_location(read_only, q2, space, check_value));
        ARIADNE_TESTING_EXPECT_EQUAL(callbacks, 3u);
        ARIADNE_TESTING_PROVE(not read_only.has_value(q2));
        ARIADNE_TESTING_EXPECT_EQUAL(materializations, 1u);
    }

    Void test_lazy_family() {
        MonolithicHybridSpace spaces;
        const DiscreteLocation q1(1);
        const DiscreteLocation q2(2);
        const DiscreteLocation invalid(3);
        spaces.new_location(q1, RealSpace({RealVariable("x")}));
        spaces.new_location(q2, RealSpace({RealVariable("x"), RealVariable("y")}));

        SizeType constructions = 0u;
        Hybrid<SizeType> items(
            HybridSpace(spaces),
            [&constructions](const DiscreteLocation&, const RealSpace& space) {
                ++constructions;
                return space.dimension();
            });

        ARIADNE_TESTING_PROVE(items.has_location(q2));
        ARIADNE_TESTING_PROVE(not items.has_value(q2));
        ARIADNE_TESTING_EXPECT_EQUAL(items.size(), 0u);
        ARIADNE_TESTING_EXPECT_EQUAL(items[q2], 2u);
        ARIADNE_TESTING_EXPECT_EQUAL(constructions, 1u);
        ARIADNE_TESTING_EXPECT_EQUAL(items[q2], 2u);
        ARIADNE_TESTING_EXPECT_EQUAL(constructions, 1u);
        ARIADNE_TESTING_PROVE(items.has_value(q2));
        ARIADNE_TESTING_PROVE(items.has_location(q1));
        ARIADNE_TESTING_PROVE(not items.has_location(invalid));
        ARIADNE_TESTING_EXPECT_EQUAL(items.size(), 1u);

        const auto& const_items = items;
        ARIADNE_TESTING_EXPECT_EQUAL(const_items[q2], 2u);
        ARIADNE_TESTING_EXPECT_EXCEPTION(const_items[q1]);
        ARIADNE_TESTING_EXPECT_EQUAL(items.materialized_locations().size(), 1u);
    }
};

int main(int argc, char** argv) {
    ARIADNE_TESTING_SUITE("test_value");
    ARIADNE_TESTING_ADD_TEST(TestHybridValue, test_located);
    ARIADNE_TESTING_ADD_TEST(TestHybridValue, test_explicit_family);
    ARIADNE_TESTING_ADD_TEST(TestHybridValue, test_lazy_insertion);
    ARIADNE_TESTING_ADD_TEST(TestHybridValue, test_location_selection);
    ARIADNE_TESTING_ADD_TEST(TestHybridValue, test_lazy_family);
    return Ariadne::Testing::run_suite(ariadne_test_suite, argc, argv);
}
