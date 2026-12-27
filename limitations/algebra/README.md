# algebra limitations

the algebra module is intended to provide elementary algebra, polynomial operations, equation and inequality solving, complex arithmetic, sequences, series, linear algebra, and abstract algebra. the current dense univariate real-polynomial submodule is implemented; the remaining algebra submodules are pending.

## implementation status

| submodule | implemented | progress | limitations |
|---|---:|---:|---|
| elementary | 0/3 | 0% | [view](elementary.md) |
| polynomials | 49/49 | 100% | [view](polynomials.md) |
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
| **total** | **49/103** | **47.57%** | |

the polynomial tracker lists 49 explicit signatures: 38 public entries (including the constructor, overloads and operators) and 11 private helpers, representing 46 distinct names. overloads of insertion and integration are counted separately. additional algorithms and representations remain outside this denominator.

## testing status

| submodule | passing checks | failed checks |
|---|---:|---:|
| polynomials | 579,420 | 0 |
| other algebra submodules | not implemented | — |
| **total (ordinary suite)** | **579,420** | **0** |
| additional optional floating-point stress checks | 53 | 0 |
| **extended algebra suite** | **579,473** | **0** |

the algebra runtime target passed in 0.65 seconds in the latest development build. all 11 repository ctest targets passed in 1.17 seconds. the 14 standalone algebra type assertions also compiled, separately from runtime checks. the optional stress regressions for Karatsuba cancellation and non-dyadic division have both been resolved for the reproduced cases on the repository build.

## general limitations

- only dense, univariate, non-negative-integer-exponent polynomials are implemented.
- polynomial operands and public evaluation arguments use the same coefficient type T; mixed-type arithmetic requires explicit casting.
- integral division, integration, monic normalization, gcd and lcm can return a double-coefficient polynomial when required; definite integration can return a promoted scalar. promotion may lose precision for large integers.
- signed integer overflow may cause undefined behaviour in unchecked operations; unsigned arithmetic may wrap around.
- floating-point arithmetic is subject to cancellation, rounding and loss of precision.
- non-finite input handling is not standardized across every operation.
- multiplication uses ordinary convolution for all floating-point coefficients and integral inputs with a shorter operand of fewer than 32 coefficients; larger integral operands use recursive Karatsuba. the threshold is provisional and not benchmarked.
- polynomial division uses exact leading-coefficient elimination for integral arithmetic and a scale-relative residual check for floating-point arithmetic. large errors and nonfinite residuals are rejected; other numerical errors remain possible.
- roots() approximates real roots of arbitrary degree using long double internally, returning sorted double results with estimated multiplicities. close and repeated roots may be ill-conditioned.
- FFT, NTT, sparse, multivariate, complex-coefficient and Laurent polynomial representations are not implemented.
- complex arithmetic, equation solving, linear algebra and the remaining algebra submodules are pending.

## deferred polynomial work

- complex roots following the complex-number submodule
- Laurent, sparse and multivariate representations
- factorization, interpolation, extended gcd and FFT/NTT multiplication
- exact rational or arbitrary-precision coefficient arithmetic
- stronger floating-point error bounds, robust real-root multiplicity detection and performance benchmarking

these are later extensions and are not included in the current 49-signature denominator.

## verification and improvements

- [x] current real-polynomial implementation and doxygen documentation
- [x] coefficient representation, normalization, queries, insertion, shifting and casting
- [x] Horner evaluation and composition
- [x] arithmetic operator and compound-assignment testing
- [x] independent convolution and mixed-size multiplication testing
- [x] automatic division and integration promotion, quotient/remainder identity and exception testing
- [x] calculus, power, monic normalization, gcd and lcm testing
- [x] linear, quadratic and higher-degree real-root testing, estimated multiplicities and numerical bounds
- [x] reproduced floating-point cancellation and non-dyadic division regression tests
- [ ] mixed coefficient and evaluation type promotion
- [ ] comprehensive overflow, underflow and range checking
- [ ] standardized non-finite input handling
- [ ] calibrate the provisional multiplication crossover threshold and evaluate more stable fast floating-point multiplication
- [ ] additional ill-conditioned root and floating-point division tests
- [ ] comprehensive boundary, sanitizer and cross-platform testing
- [ ] implement other algebra submodules

## navigation

[return to limitations index](../README.md)