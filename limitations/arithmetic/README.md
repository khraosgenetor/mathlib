# arithmetic limitations

the arithmetic module provides fundamental mathematical operations, integer utilities, exponential functions, powers, roots, rounding and comparisons.

## implementation status

| submodule | implemented | progress | limitations |
|---|---:|---:|---|
| basic | 12/12 | 100% | [view](basic.md) |
| integer | 7/7 | 100% | [view](integer.md) |
| powers | 7/7 | 100% | [view](powers.md) |
| exponential | 7/7 | 100% | [view](exponential.md) |
| roots | 3/3 | 100% | [view](roots.md) |
| rounding | 6/6 | 100% | [view](rounding.md) |
| comparison | 3/3 | 100% | [view](comparison.md) |
| **total** | **45/45** | **100%** | |

the total includes 44 user-facing named functions and the shared `exponentSearch()` helper. binary and variadic forms of min() and max() are counted under their existing names.

## testing status

| submodule | passing tests |
|---|---:|
| basic | 68 |
| integer | 171 |
| powers | 183 |
| exponential | 147 |
| roots | 82 |
| rounding | 150 |
| comparison | 194 |
| **total** | **995** |

all 995 arithmetic tests passed in the latest development build (0.05 seconds in ctest). the 64 added comparison checks cover variadic minimum/maximum and global three-type clamp promotion.

a controlled five-pair A/B comparison against commit 9b8a029 with the same original test file and `g++ -std=c++17 -O2` found median runtimes of 29.38 ms (old) and 29.53 ms (new). no meaningful performance regression was detected in that workload. comprehensive benchmarks remain pending.

## general limitations

- arithmetic overflow and underflow are not universally detected.
- signed integer overflow may result in undefined behaviour.
- unsigned integer arithmetic may wrap around.
- floating-point operations are subject to precision loss, rounding errors and numerical cancellation.
- handling of NaN, infinity and signed zero is not standardized.
- global variadic numeric promotion is integrated into the comparison submodule, including the three operands of clamp(); promotion is not yet integrated consistently into other submodules.
- mixed signedness may produce unexpected results in functions using standard c++ promotion rules.
- arbitrary-precision arithmetic is not supported.
- computational efficiency has not been comprehensively benchmarked.
- numerical correctness across all representable inputs is not guaranteed.
- some functions inherit limitations from other arithmetic functions on which they depend.
- powers and exponential have a mutual dependency that requires consistent header declarations.

## pending functions

none; all 45 currently listed arithmetic functions, including the shared exponent-search helper, are implemented.

## verification and improvements

- [x] initial testing of implemented functions
- [x] comparison against standard library reference functions
- [x] selected mathematical identity testing
- [x] selected return type testing
- [x] selected exception testing
- [x] dedicated tests for exponent search and floor/ceiling exponent functions
- [x] selected numerical stability and subnormal regression tests
- [x] standalone powers and exponential header compilation on GCC
- [x] earlier arithmetic undefined-behaviour and float-cast-overflow sanitizer testing on GCC
- [x] variadic minimum/maximum, global promotion, NaN and signed-zero selection regression tests
- [ ] rerun sanitizer tests on the expanded current suite
- [ ] numeric promotion integration
- [ ] comprehensive overflow and underflow detection
- [ ] standardized non-finite input handling
- [ ] comprehensive boundary testing
- [ ] standalone header compilation testing
- [ ] circular header dependency testing
- [ ] additional sanitizer testing
- [ ] cross-compiler testing
- [ ] cross-platform testing
- [ ] numerical stability benchmarking
- [ ] performance benchmarking

## navigation

[return to limitations index](../README.md)