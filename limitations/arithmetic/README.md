# arithmetic limitations

the arithmetic module provides fundamental mathematical operations, integer utilities, exponential functions, powers, roots, rounding, and comparisons.

## implementation status

| submodule | implemented | progress | limitations |
|---|---:|---:|---|
| basic | 12/12 | 100% | [view](basic.md) |
| integer | 2/7 | 28.57% | [view](integer.md) |
| powers | 4/4 | 100% | [view](powers.md) |
| exponential | 7/7 | 100% | [view](exponential.md) |
| roots | 3/3 | 100% | [view](roots.md) |
| rounding | 6/6 | 100% | [view](rounding.md) |
| comparison | 3/3 | 100% | [view](comparison.md) |
| total | 37/42 | 88.10% | |

## testing status

| submodule | passing tests |
|---|---:|
| basic | 68 |
| integer | 11 |
| powers | 89 |
| exponential | 123 |
| roots | 82 |
| rounding | 150 |
| comparison | 130 |
| total | 653 |

all 653 arithmetic tests have passed on the current development environment.

## general limitations

- arithmetic overflow and underflow are not universally detected.
- signed integer overflow may result in undefined behaviour.
- unsigned integer arithmetic may wrap around.
- floating-point operations are subject to precision loss, rounding errors, and numerical cancellation.
- handling of NaN, infinity, and signed zero is not standardized.
- numeric promotion is currently integrated into the comparison submodule but not consistently across other submodules.
- mixed signedness may produce unexpected results in functions using standard c++ promotion rules.
- arbitrary-precision arithmetic is not supported.
- computational efficiency has not been comprehensively benchmarked.
- numerical correctness across all representable inputs is not guaranteed.
- some functions inherit limitations from other arithmetic functions on which they depend.

## pending functions

- [ ] `gcd()`
- [ ] `lcm()`
- [ ] `is_prime()`
- [ ] `is_even()`
- [ ] `is_odd()`

## verification and improvements

- [x] initial testing of implemented functions
- [x] comparison against standard library reference functions
- [x] selected mathematical identity testing
- [x] selected return type testing
- [x] selected exception testing
- [ ] numeric promotion integration
- [ ] comprehensive overflow and underflow detection
- [ ] standardized non-finite input handling
- [ ] comprehensive boundary testing
- [ ] standalone header compilation testing
- [ ] sanitizer testing
- [ ] cross-compiler testing
- [ ] cross-platform testing
- [ ] numerical stability benchmarking
- [ ] performance benchmarking

## navigation

[return to limitations index](../README.md)