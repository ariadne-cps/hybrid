#!/usr/bin/env python3
"""Tour of hybrid *representations*, without automata or dynamics."""

from pyariadne_hybrid import (
    DiscreteLocation,
    HybridSpace,
    MonolithicHybridSpace,
    Real,
    RealBox,
    RealInterval,
    RealSpace,
    RealVariable,
    are_distinguishable,
)


def section(title):
    print(f"\n== {title} ==")


def show(label, value):
    print(f"{label}: {value}")


def tutorial_hybrid():
    section("Discrete locations")
    stationary = DiscreteLocation(0)
    moving = DiscreteLocation(1)
    assert are_distinguishable(stationary, moving)
    show("stationary location", stationary)
    show("moving location", moving)

    section("Continuous state variables in each location")
    x = RealVariable("x")
    velocity = RealVariable("velocity")
    position = RealSpace([x])
    position_velocity = RealSpace([x, velocity])

    locations = MonolithicHybridSpace()
    locations.new_location(stationary, position)
    locations.new_location(moving, position_velocity)
    space = HybridSpace(locations)

    assert space.has_location(stationary)
    assert space.has_location(moving)
    assert space.space(stationary).dimension() == 1
    assert space.space(moving).dimension() == 2
    show("hybrid space", space)
    show("dimension in stationary location", space.space(stationary).dimension())
    show("dimension in moving location", space.space(moving).dimension())

    section("A continuous box associated with a location")
    # The standalone Hybrid Python binding exposes the location and the
    # continuous box separately; concrete HybridRealBox belongs to Evolution.
    real_box = RealBox([
        RealInterval(Real(0), Real(1)),
        RealInterval(Real(-1), Real(1)),
    ])
    # RealSpace has no Python __eq__; check the actual variable ordering.
    moving_space = space.space(moving)
    assert moving_space.dimension() == position_velocity.dimension()
    assert moving_space.index(x) == 0
    assert moving_space.index(velocity) == 1
    assert real_box.dimension() == moving_space.dimension()
    show("box location", moving)
    show("box", real_box)
    show("box dimension", real_box.dimension())

    section("Which layer provides what?")
    print("Hybrid: discrete locations, spaces and location-indexed variable domains.")
    print("System: dynamical systems and automata (not used here).")
    print("Evolution: concrete hybrid sets, rendering and evolution algorithms (not used here).")
    print("Reasoning: reachability and safety analysis (not used here).")


if __name__ == "__main__":
    tutorial_hybrid()
