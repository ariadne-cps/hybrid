# Ariadne Hybrid

[![Format Status](https://github.com/ariadne-cps/hybrid/actions/workflows/format.yml/badge.svg)](https://github.com/ariadne-cps/hybrid/actions/workflows/format.yml)
[![macOS Status](https://github.com/ariadne-cps/hybrid/actions/workflows/macos.yml/badge.svg)](https://github.com/ariadne-cps/hybrid/actions/workflows/macos.yml)
[![Ubuntu Status](https://github.com/ariadne-cps/hybrid/actions/workflows/ubuntu.yml/badge.svg)](https://github.com/ariadne-cps/hybrid/actions/workflows/ubuntu.yml)
[![Windows Status](https://github.com/ariadne-cps/hybrid/actions/workflows/win.yml/badge.svg)](https://github.com/ariadne-cps/hybrid/actions/workflows/win.yml)
[![Sanitizers Status](https://github.com/ariadne-cps/hybrid/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/ariadne-cps/hybrid/actions/workflows/sanitizers.yml)
[![Coverage Status](https://github.com/ariadne-cps/hybrid/actions/workflows/coverage.yml/badge.svg)](https://github.com/ariadne-cps/hybrid/actions/workflows/coverage.yml)
[![codecov](https://codecov.io/gh/ariadne-cps/hybrid/branch/main/graph/badge.svg)](https://codecov.io/gh/ariadne-cps/hybrid)

Ariadne Hybrid is the standalone C++20 hybrid-space representation layer used by Ariadne. It provides discrete locations, hybrid spaces, location-indexed variable domains, and abstract hybrid-set interfaces on top of Symbolic. Concrete hybrid sets, drawing adapters and evolution algorithms belong to Evolution; dynamical systems and automata belong to System, while reachability analysis belongs to Reasoning.
Although independently maintained and usable, this repository is also part of the [Ariadne repository structure](https://github.com/ariadne-cps/ariadne/blob/main/doc/structure.md).

## Layout

Public headers live under `include/hybrid`, implementations under `src`, and C++ tests under `tests`. The repository uses `ss` for its pinned Git submodules. Python bindings and smoke tests live under `python`. The C++ and Python tutorial programs live together in the top-level `tutorial/` directory.

The umbrella header is `include/ariadne-hybrid.hpp`.

## Dependencies

Hybrid depends directly on:

- [ariadne-cps/symbolic](https://github.com/ariadne-cps/symbolic), the only direct functional dependency.
- [ariadne-cps/build](https://github.com/ariadne-cps/build), for shared build configuration.
- [ariadne-cps/testing](https://github.com/ariadne-cps/testing), pinned at `ss/tst`, for C++ tests only; not a production dependency.

Symbolic supplies the lower Ariadne layers transitively. C++ unit tests use independent `Ariadne::Testing::ContextFixture` cases.

## Build

```bash
git clone --recurse-submodules https://github.com/ariadne-cps/hybrid.git
cd hybrid
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel --target everything
ctest --test-dir build --output-on-failure
```

The C++ and Python examples are available in [the Hybrid tutorial](tutorial/README.md), which includes standalone build and run instructions.

## Python bindings

When a compatible Python development environment is available, the standalone build produces the combined `pyariadne_hybrid` extension from Symbolic and Hybrid bindings. The smoke test `python/tests/test_hybrid.py` checks discrete locations and hybrid spaces. Concrete hybrid boxes are bound in Evolution.

## Contribution guidelines

If you would like to contribute to Ariadne Hybrid, please contact the developer:

- Luca Geretti <luca.geretti@univr.it>
