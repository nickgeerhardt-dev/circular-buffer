# Circular Buffer (STL-compatible container)

An STL-compatible ring buffer container: a class template parameterized by the element type
and an allocator, with the maximum size set in the constructor. The goal was to make it behave
like a "real" standard container, not just a toy.

It aims to satisfy the standard named requirements as far as reasonable:
- *Container*, *SequenceContainer*, *ReversibleContainer*, *AllocatorAwareContainer*
- a **random-access iterator**, so standard algorithms work on it

with the expected complexities: `push_back` / `pop_back` / `push_front` / `pop_front` in O(1),
`insert` / `erase` / `clear` in O(N). It can also grow like a vector — doubling its capacity
when it fills up.

Getting the iterator and allocator behaviour right (and not using any standard container to do
it) was the main challenge. I covered it thoroughly with GoogleTest and track line coverage
in CI.

**Build & test (with coverage)**
```sh
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DWITH_COVERAGE=ON
cmake --build build
cmake --build build --target coverage   # report in build/coverage.html
```
Container in [`lib/`](lib), tests in [`tests/`](tests).
