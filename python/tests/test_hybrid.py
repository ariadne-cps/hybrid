"""Smoke tests for genuine hybrid representations in the composed pyariadne_hybrid extension."""

from pyariadne_hybrid import (
    DiscreteLocation,
    HybridSpace,
    MonolithicHybridSpace,
    RealSpace,
    RealVariable,
    are_distinguishable,
    are_same,
)


def test_discrete_locations():
    first = DiscreteLocation(1)
    copy = DiscreteLocation(1)
    second = DiscreteLocation(2)

    assert first == copy
    assert first != second
    assert are_same(first, copy)
    assert are_distinguishable(first, second)
    assert str(first)


def test_space():
    x = RealVariable("x")
    location = DiscreteLocation(1)
    y = RealVariable("y")
    real_space = RealSpace([x, y])

    monolithic = MonolithicHybridSpace()
    monolithic.new_location(location, real_space)
    assert monolithic.has_location(location)
    assert str(monolithic)

    space = HybridSpace(monolithic)
    assert space.has_location(location)
    resolved_space = space.space(location)
    assert resolved_space.dimension() == 2
    assert resolved_space.index(x) == 0
    assert resolved_space.index(y) == 1


