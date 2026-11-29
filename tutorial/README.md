# Ariadne Hybrid tutorial

These short, standalone programs show what the **Hybrid** representation
layer provides, without constructing a dynamical system or running evolution
or reachability algorithms.

The programs cover discrete locations, continuous variables indexed by
location, and hybrid spaces. The C++ example demonstrates a
`HybridVariablesBox<ExactIntervalType>`, a symbolic location-indexed box
that does not require Drawing or Expression Set. The Python example uses
the subset exposed by standalone `pyariadne_hybrid`: it associates a
continuous `RealBox` with a discrete location explicitly. Concrete
`HybridRealBox` and its Python binding belong to Evolution, not Hybrid.

## Build the library

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel --target everything
cmake --install build --prefix install
```

Python bindings require a compatible Python development environment.

## C++ tutorial

Build the tutorial **separately**, against the installed library:

```bash
cmake -S tutorial -B tutorial/build -DCMAKE_PREFIX_PATH="$PWD/install"
cmake --build tutorial/build --parallel
./tutorial/build/tutorial_hybrid
```

On Windows, run `tutorial/build/tutorial_hybrid.exe`. A shared-library
installation may need its `lib` directory on the runtime library search
path (or `bin` on Windows), as with the Symbolic tutorial.

## Python tutorial

Run the installed `pyariadne_hybrid` extension. For a non-system install, add
`install/lib/pythonX.Y/site-packages` (or
`install/Lib/site-packages` on Windows) to `PYTHONPATH` and ensure the
library loader can locate the installed shared libraries, then run:

```bash
python tutorial/tutorial_hybrid.py
```

This program is executable as an ordinary script; it doesn't rely on pytest.
