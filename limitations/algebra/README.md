# algebra limitations

the algebra module is intended to provide elementary algebra, polynomial operations, equation and inequality solving, complex arithmetic, sequences, series, linear algebra, and abstract algebra. only the dense univariate polynomial submodule is partially implemented at present.

## implementation status

| submodule | implemented | progress | limitations |
|---|---:|---:|---|
| elementary | 0/3 | 0% | [view](elementary.md) |
| polynomials | 20/28 | 71.43% | [view](polynomials.md) |
| equations | 0/3 | 0% | [view](equations.md) |
| inequalities | 0/2 | 0% | [view](inequalities.md) |
| complex | 0/7 | 0% | [view](complex.md) |
| sequences | 0/2 | 0% | [view](sequences.md) |
| series | 0/2 | 0% | [view](series.md) |
| linear/matrices | 0/7 | 0% | pending |
| linear/determinants | 0/3 | 0% | pending |
| linear/vectors | 0/6 | 0% | pending |
| linear/vector_spaces | 0/4 | 0% | pending |
| linear/eigenvalues | 0/2 | 0% | pending |
| linear/decompositions | 0/4 | 0% | pending |
| abstract/groups | 0/3 | 0% | pending |
| abstract/rings | 0/2 | 0% | pending |
| abstract/fields | 0/2 | 0% | pending |
| abstract/modules | 0/2 | 0% | pending |
| **total** | **20/82** | **24.39%** | |

the polynomial count includes 16 public entries (constructor, member functions and operator overloads) and 4 private helpers. the polynomial tracker has been expanded to 28 entries. more advanced algorithms may be added to the tracker later.

## testing status

| submodule | passing checks | failed checks |
|---|---:|---:|
| polynomials | 565,674 | 0 |
| other algebra submodules | not implemented | — |
| **total (ordinary suite)** | **565,674** | **0** |

the algebra runtime target passed in 2.10 seconds on the current development environment. all six ctest targets passed, including the existing arithmetic and core tests. the optional floating-point stress mode is excluded from the ordinary suite; known failures in this mode were reproduced with a temporary copy of the implementation, not verified on the repository's build.

## general limitations

- only dense, univariate, non-negative-integer-exponent polynomials are implemented.
- polynomial operands and evaluation arguments use the same coefficient type T; mixed-type promotion is not implemented.
- signed integer overflow may result in undefined behaviour; unsigned arithmetic may wrap around.
- floating-point arithmetic is subject to cancellation, rounding, and loss of precision.
- non-finite input handling is not standardized.
- polynomial long division may reject fractional integral quotients or valid floating-point divisions when leading-coefficient cancellation is not exact.
- multiplication uses discrete convolution for constant operands and recursive Karatsuba otherwise; the crossover threshold is not benchmarked.
- FFT, NTT, sparse, multivariate and Laurent polynomial representations are not implemented.
- complex arithmetic, equation solving, linear algebra and the remaining algebra submodules are pending.

## pending polynomial functions

- `differentiate()`
- `integrate()`
- `power()`
- `compose()`
- `monic()`
- `gcd()`
- `lcm()`
- `roots()`

factorization, interpolation, extended gcd and FFT/NTT multiplication are planned later and are not included in the current implementation count.

## verification and improvements

- [x] initial polynomial implementation and doxygen documentation
- [x] coefficient representation, normalization and query tests
- [x] Horner evaluation and polynomial arithmetic tests
- [x] comparison of Karatsuba with independent convolution, including odd and unequal input sizes
- [x] polynomial long division, remainder and operator tests
- [x] selected quotient/remainder identity and exception testing
- [ ] complete the polynomial submodule
- [ ] mixed coefficient and evaluation type promotion
- [ ] support fractional integral quotients and antiderivatives
- [ ] resolve floating-point cancellation in Karatsuba and division
- [ ] comprehensive overflow, underflow and range checking
- [ ] standardized non-finite input handling
- [ ] benchmark multiplication algorithm selection
- [ ] comprehensive boundary, sanitizer and cross-platform testing
- [ ] implement other algebra submodules

## navigation

[return to limitations index](../README.md)