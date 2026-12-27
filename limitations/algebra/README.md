# algebra limitations

the algebra module is intended to provide elementary algebra, polynomial operations, equation and inequality solving, complex arithmetic, sequences, series, linear algebra, and abstract algebra. the current dense univariate real-polynomial and arithmetic/geometric series submodules are implemented within their tracked scope. the sequence tracker remains unchanged until sequence inversion is complete.

## implementation status

| submodule | implemented | progress | limitations |
|---|---:|---:|---|
| elementary | 0/3 | 0% | [view](elementary.md) |
| polynomials | 49/49 | 100% | [view](polynomials.md) |
| equations | 0/3 | 0% | [view](equations.md) |
| inequalities | 0/2 | 0% | [view](inequalities.md) |
| complex | 0/7 | 0% | [view](complex.md) |
| sequences | 0/2 | 0% | [view](sequences.md) |
| series | 4/4 | 100% | [view](series.md) |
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
| **total** | **53/105** | **50.48%** | |

the polynomial tracker lists 49 explicit signatures: 38 public entries (including the constructor, overloads and operators) and 11 private helpers, representing 46 distinct names. overloads of insertion and integration are counted separately. additional algorithms and representations remain outside this denominator.

the series tracker now includes four public functions: `arithmeticSum()`, `arithmeticSumFromTerms()`, `geometricSum()`, and `infiniteGeometricSum()`. the two additional functions expand the original algebra denominator from 103 to 105. `PromotedSeriesScalar<T>` is a type alias and is not counted as a function. sequence inversion and its documentation update are deferred.

## testing status

| submodule | passing checks | failed checks |
|---|---:|---:|
| polynomials | 579,420 | 0 |
| series | pending CI verification | — |
| **previous ordinary polynomial suite** | **579,420** | **0** |
| additional floating-point stress checks in previous suite | 53 | 0 |
| **previous extended polynomial suite** | **579,473** | **0** |

the polynomial runtime target passed in 0.65 seconds in the previously reported development build. all 11 repository ctest targets passed in 1.17 seconds in that build. the 14 standalone algebra type assertions also compiled, separately from runtime checks. the stress regressions for Karatsuba cancellation and non-dyadic division have both been resolved for the reproduced cases on the repository build.

the GitHub Actions workflow now runs 12 CTest targets, including both ordinary algebra and `algebra_stress_fp_test` (which invokes `algebra_test --stress-fp`). the `build-and-test` check is required on pull requests targeting main. publishing a new release also requires successful CI on the exact merged main commit. the expanded series test results are pending confirmation; the previous counts are not presented as results of the new suite.

## series implementation

| function | return behaviour | time | auxiliary space |
|---|---|---:|---:|
| `arithmeticSum(a, d, n)` | common numeric type | O(1) | O(1) |
| `arithmeticSumFromTerms(a, l, n)` | integral result or promoted double for fractional sums; floating-point common type otherwise | O(1) | O(1) |
| `geometricSum(a, r, n)` | common numeric type | O(log n) | O(1) |
| `infiniteGeometricSum(a, r)` | common numeric type | O(1) | O(1) |

the finite geometric series uses iterative summation by squaring rather than the division-based closed form. this preserves integral arithmetic when representable and avoids cancellation from dividing by a small `1 - r` near unity. the finite arithmetic series uses the first and last terms and parity-aware division for integral endpoints. see [series.md](series.md) for details.

## series limitations

- the four functions cover finite AP sums, finite AP sums from endpoints, finite GP sums, and convergent infinite GP sums; general numerical series and convergence detection are outside the current scope.
- finite sums accept non-negative integer term counts; negative counts are rejected and zero terms produce zero. the endpoint-based AP function requires equal endpoints for a single-term progression.
- endpoint-based AP sums can be fractional even when both endpoints are integers. integral input types therefore use `PromotedSeriesScalar<T>` (a conditional `std::variant<T, double>`); floating-point input types return the common numeric type directly.
- type promotion for fractional results is not overflow detection. intermediate products, endpoint sums and last-term calculations can exceed the representable range even when the mathematical result is representable. signed overflow remains undefined behaviour and unsigned arithmetic may wrap.
- finite GP summation handles zero first terms and ratios 0, 1 and -1 explicitly when representable; its logarithmic algorithm does not eliminate intermediate overflow, underflow, or rounding error.
- an infinite geometric series converges only when the absolute common ratio is strictly less than 1 (the API uses this convergence condition). for integral ratios, only zero is in this domain. ratios near the convergence boundary may magnify floating-point error.
- conversion to the common numeric type and to double on fractional promotion can lose precision. handling non-finite values is not standardized across the entire algebra module.
- inferring geometric sums from endpoints and term count is deferred because the common ratio can be ambiguous; sequence inversion is also deferred.
- comprehensive numerical boundary, overflow and cross-platform verification remains pending.

## general limitations

- the polynomial submodule supports only dense, univariate polynomials with non-negative integer exponents.
- polynomial operands and public evaluation arguments use the same coefficient type T; mixed-type arithmetic requires explicit casting.
- integral division, integration, monic normalization, gcd and lcm can return a double-coefficient polynomial when required; definite integration can return a promoted scalar. promotion may lose precision for large integers.
- signed integer overflow may cause undefined behaviour in unchecked operations; unsigned arithmetic may wrap around.
- floating-point arithmetic is subject to cancellation, rounding and loss of precision.
- non-finite input handling is not standardized across every operation.
- multiplication uses ordinary convolution for all floating-point coefficients and integral inputs with a shorter operand of fewer than 32 coefficients; larger integral operands use recursive Karatsuba. the threshold is provisional and not benchmarked.
- polynomial division uses exact leading-coefficient elimination for integral arithmetic and a scale-relative residual check for floating-point arithmetic. large errors and nonfinite residuals are rejected; other numerical errors remain possible.
- roots() approximates real roots of arbitrary degree using long double internally, returning sorted double results with estimated multiplicities. close and repeated roots may be ill-conditioned.
- FFT, NTT, sparse, multivariate, complex-coefficient and Laurent polynomial representations are not implemented.
- complex arithmetic, equation solving, linear algebra and other uncompleted algebra submodules are pending.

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
- [x] current finite arithmetic and finite/infinite geometric series implementation
- [x] series endpoint-based scalar promotion and logarithmic finite GP summation
- [x] register ordinary and floating-point stress algebra testing with CTest and GitHub Actions
- [ ] confirm series runtime and compile-time tests in CI
- [ ] mixed coefficient and evaluation type promotion
- [ ] comprehensive overflow, underflow and range checking
- [ ] standardized non-finite input handling
- [ ] calibrate the provisional multiplication crossover threshold and evaluate more stable fast floating-point multiplication
- [ ] additional ill-conditioned root and floating-point division tests
- [ ] comprehensive boundary, sanitizer and cross-platform testing
- [ ] implement other algebra submodules

## navigation

[return to limitations index](../README.md)
