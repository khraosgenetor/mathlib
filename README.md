# mathlib
[![License: MPL 2.0](https://img.shields.io/badge/License-MPL_2.0-blue.svg)](LICENSE.md)

[![mathlib CI](https://github.com/khraosgenetor/mathlib/actions/workflows/ci.yml/badge.svg)](https://github.com/khraosgenetor/mathlib/actions/workflows/ci.yml)

a c++ mathematical library, written from scratch. the aim is to implement mathematical functions without relying on `<cmath>` for the core implementations.

currently under development.

## license

mathlib is licensed under the Mozilla Public License 2.0 (MPL-2.0).

the library can be used, modified and distributed for both personal and commercial purposes, subject to the terms of the license.

see [LICENSE.md](LICENSE.md) for the full licensing terms.

## continuous integration

[GitHub Actions](https://github.com/khraosgenetor/mathlib/actions/workflows/ci.yml) automatically configures the C++17 project, builds the CMake targets and runs CTest on pull requests targeting main and pushes to main. the workflow can also be triggered manually.

- the `build-and-test` job is required before merging a pull request into main.
- all 12 registered CTest targets are included: arithmetic, core, eight expected compilation-failure tests, ordinary algebra, and algebra with `--stress-fp`.
- direct changes to main require a pull request; the branch must be up to date and its required checks must pass before merging.
- releases are published after a successful pull request merge and successful main-branch CI for the exact merged commit. the local release workflow creates a GPG-signed version tag and publishes the corresponding GitHub release.
- the most recently reported successful pull request CI run was PR #1; the series changes still require verification.

to reproduce the test suite locally:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure --no-tests=error
```

the extended algebra target repeats the ordinary algebra assertions and adds floating-point stress checks; repeated assertions are not counted twice in the verification totals.

## implementation tracker

`[x]` / ☑ = implemented; `[ ]` / ☐ = pending; ◐ = partially implemented. implementation does not mean tested or numerically complete.

- [x] arithmetic runtime testing (995/995 passed)
- [x] arithmetic implementation and doxygen documentation (45/45 named entries)
- [x] core compile-time testing (132/132 passed)
- [x] core negative compilation testing (8/8 passed)
- [x] variadic numeric promotion, minimum and maximum; global three-type clamp promotion
- [x] dense univariate real-polynomial implementation and doxygen documentation (49/49 signatures)
- [x] real-polynomial ordinary runtime testing (579,420/579,420 passed)
- [x] real-polynomial floating-point stress testing (579,473/579,473 passed, including 53 additional checks)
- [x] finite arithmetic and finite/infinite geometric series implementation (4/4 functions)
- [x] automated CMake/CTest verification through GitHub Actions
- [x] required CI checks and pull requests for changes to main
- [ ] confirm the expanded series test suite through CI
- [x] resolve the two previously reproduced Karatsuba cancellation and non-dyadic division regressions
- [ ] complex polynomial roots, Laurent polynomials and additional polynomial algorithms
- [ ] broader numeric promotion integration and mixed-type polynomial arithmetic
- [ ] standardized NaN, infinity, and signed-zero handling
- [x] earlier arithmetic undefined-behaviour and float-cast-overflow sanitizer testing on GCC
- [ ] rerun sanitizer checks on the expanded suites
- [ ] cross-platform and cross-compiler testing
- [ ] comprehensive numerical and edge-case testing
- [ ] performance and numerical stability benchmarking

implemented functions: 98/391 (25.06%)

arithmetic implementation: 45/45 (100%)

algebra implementation: 53/105 (50.48%)

polynomials implementation: 49/49 (100% of the current real-polynomial scope)

series implementation: 4/4 (100% of the current arithmetic and geometric series scope)

the sequence tracker and its contribution to the implementation totals are intentionally unchanged until sequence inversion is complete. the series count includes two additional functions beyond the original planned two.

the arithmetic implementation count includes 44 user-facing named functions and the shared `exponentSearch()` helper. variadic overloads of `min()` and `max()` remain part of their existing named entries. the polynomial tracker counts explicit signatures separately: 38 public signatures (including the constructor and operator overloads) and 11 private helpers, or 46 distinct names. the three additional overloads are the second forms of `insertBefore()`, `insertAfter()`, and `integral()`. core type utilities and later features outside the current tracker are not included in the function count.

last reported exact ordinary verification total (before the sequence and series additions): 580,555/580,555 (100% of that counted suite)

baseline verification breakdown: 995 arithmetic runtime checks, 579,420 algebra runtime checks, 132 core compile-time checks, and 8 core negative compilation checks. the algebra test file also contains 14 standalone API type assertions, verified by compilation but not separately included in the runtime/core totals.

baseline extended verification: 580,608/580,608 counted checks when including the 53 additional algebra stress checks. the extended stress total includes the ordinary algebra checks, so the two totals must not be added together. updated exact check counts will be recorded after the expanded suite is verified.

previous real-polynomial development build: all 11/11 ctest targets passed in 1.17 seconds, including the 8 expected compilation failures. arithmetic took 0.05 seconds and algebra 0.65 seconds. these are test-suite timings, not individual algorithm benchmarks. the two previously failing floating-point stress cases now pass after selecting convolution for floating-point polynomials and using a scale-aware division cancellation check. prior arithmetic sanitizer results are historical; the expanded suites have not been rerun under sanitizers on the current repository build.

a controlled comparison of the prior and current arithmetic implementations on the same original test workload with GCC, `-std=c++17 -O2`, gave median runtimes of 29.38 ms and 29.53 ms respectively (five paired runs). no substantial regression was detected in that workload; comprehensive benchmarking and the Karatsuba crossover calibration remain pending.

see [known limitations](limitations/README.md) for module-specific limitations, testing details, and pending improvements.

### arithmetic testing status

| submodule | implemented | tests passed | tests failed |
| --- | ---: | ---: | ---: |
| basic | 12/12 | 68 | 0 |
| exponential | 7/7 | 147 | 0 |
| powers | 7/7 | 183 | 0 |
| roots | 3/3 | 82 | 0 |
| rounding | 6/6 | 150 | 0 |
| comparison | 3/3 | 194 | 0 |
| integer | 7/7 | 171 | 0 |
| total | 45/45 | 995 | 0 |

### algebra testing status

| submodule | implemented | tests passed | tests failed |
| --- | ---: | ---: | ---: |
| polynomials | 49/49 | 579,420 | 0 |
| series | 4/4 | pending CI verification | — |
| total (tracked implementation) | 53/105 | 579,420 (previous baseline) | 0 (previous baseline) |

the verified numeric counts refer to the previous polynomial suite in `tests/algebra.cpp`. the extended `--stress-fp` mode passed 579,473 checks in that baseline, including 53 additional checks. sequence tracker updates are deferred until sequence inversion is complete. the series implementation is complete within its current scope, but its updated test results have not yet been reported.

see [polynomial limitations](limitations/algebra/polynomials.md) and [series limitations](limitations/algebra/series.md) for known restrictions.

### series

| function | description | time complexity |
| --- | --- | --- |
| `arithmeticSum(a, d, n)` | sum of the first n terms of an AP | O(1) |
| `arithmeticSumFromTerms(a, l, n)` | AP sum from its first and last terms; conditional scalar promotion for fractional results | O(1) |
| `geometricSum(a, r, n)` | sum of the first n terms of a GP using iterative summation by squaring | O(log n) for positive n |
| `infiniteGeometricSum(a, r)` | convergent infinite GP sum, valid for absolute ratio less than one | O(1) |

all four functions use constant auxiliary space and common numeric type promotion. finite sums support zero terms and reject negative term counts. the series submodule is complete for these four functions; unchecked integer overflow and floating-point rounding remain limitations.

### modules and submodules

- [x] arithmetic
  - [x] basic
  - [x] exponential
  - [x] powers
  - [x] roots
  - [x] rounding
  - [x] comparison
  - [x] integer
- [ ] algebra (partially implemented)
  - [ ] elementary
  - [x] polynomials (49/49; current real-polynomial scope)
  - [ ] equations
  - [ ] inequalities
  - [ ] complex
  - [ ] sequences
  - [x] series (4/4)
  - [ ] linear
    - [ ] matrices
    - [ ] determinants
    - [ ] vectors
    - [ ] vector_spaces
    - [ ] eigenvalues
    - [ ] decompositions
  - [ ] abstract
    - [ ] groups
    - [ ] rings
    - [ ] fields
    - [ ] modules
- [ ] trigonometry
  - [ ] angles
  - [ ] circular
  - [ ] inverse
  - [ ] hyperbolic
  - [ ] inverse_hyperbolic
  - [ ] identities
- [ ] geometry
  - [ ] euclidean
    - [ ] planar
    - [ ] solid
  - [ ] coordinate
    - [ ] cartesian
    - [ ] polar
    - [ ] cylindrical
    - [ ] spherical
  - [ ] conics
  - [ ] transformations
  - [ ] differential
  - [ ] computational
- [ ] calculus
  - [ ] limits
  - [ ] continuity
  - [ ] differential
  - [ ] integral
  - [ ] multivariable
  - [ ] vector
  - [ ] series
  - [ ] differential_equations
    - [ ] ordinary
    - [ ] partial
- [ ] number_theory
  - [ ] divisibility
  - [ ] primes
  - [ ] factorization
  - [ ] modular
  - [ ] diophantine
- [ ] discrete
  - [ ] logic
  - [ ] sets
  - [ ] relations
  - [ ] graph_theory
  - [ ] boolean_algebra
  - [ ] recurrence
  - [ ] combinatorics
    - [ ] counting
    - [ ] permutations
    - [ ] combinations
    - [ ] partitions
- [ ] probability
  - [ ] events
  - [ ] conditional
  - [ ] bayesian
  - [ ] random_variables
  - [ ] stochastic
  - [ ] distributions
    - [ ] discrete
    - [ ] continuous
- [ ] statistics
  - [ ] descriptive
  - [ ] inferential
  - [ ] correlation
  - [ ] regression
  - [ ] sampling
  - [ ] time_series
- [ ] analysis
  - [ ] real
  - [ ] complex
  - [ ] functional
  - [ ] harmonic
  - [ ] measure
- [ ] numerical
  - [ ] approximation
  - [ ] interpolation
  - [ ] root_finding
  - [ ] integration
  - [ ] differentiation
  - [ ] linear_solvers
  - [ ] error_analysis
- [ ] optimization
  - [ ] linear
  - [ ] nonlinear
  - [ ] convex
  - [ ] constrained
  - [ ] unconstrained
  - [ ] integer
- [ ] transforms
  - [ ] fourier
  - [ ] laplace
  - [ ] wavelet
  - [ ] z_transform
- [ ] special_functions
  - [ ] gamma
  - [ ] beta
  - [ ] bessel
  - [ ] elliptic
  - [ ] zeta
  - [ ] orthogonal_polynomials
- [ ] topology
  - [ ] point_set
  - [ ] algebraic
  - [ ] differential
  - [ ] computational

## module / submodule overview

| module | submodule | desc | implement_check |
| --- | --- | --- | :---: |
| arithmetic | basic | basic arithmetic operations | ☑ |
| arithmetic | exponential | exponential and logarithmic functions | ☑ |
| arithmetic | powers | integer and real exponentiation and exponent search | ☑ |
| arithmetic | roots | root extraction | ☑ |
| arithmetic | rounding | rounding and truncation | ☑ |
| arithmetic | comparison | numeric comparisons | ☑ |
| arithmetic | integer | integer properties and operations | ☑ |
| algebra | elementary | elementary algebra | ☐ |
| algebra | polynomials | dense univariate real-polynomial operations | ☑ |
| algebra | equations | equation solving | ☐ |
| algebra | inequalities | inequality solving | ☐ |
| algebra | complex | complex arithmetic | ☐ |
| algebra | sequences | sequence operations | ☐ |
| algebra | series | finite arithmetic and finite/infinite geometric series | ☑ |
| algebra | linear/matrices | matrix operations | ☐ |
| algebra | linear/determinants | determinants | ☐ |
| algebra | linear/vectors | vector operations | ☐ |
| algebra | linear/vector_spaces | vector spaces | ☐ |
| algebra | linear/eigenvalues | eigenvalues and eigenvectors | ☐ |
| algebra | linear/decompositions | matrix factorizations | ☐ |
| algebra | abstract/groups | group operations | ☐ |
| algebra | abstract/rings | ring properties | ☐ |
| algebra | abstract/fields | field properties | ☐ |
| algebra | abstract/modules | algebraic modules | ☐ |
| trigonometry | angles | angle conversion | ☐ |
| trigonometry | circular | circular trigonometry | ☐ |
| trigonometry | inverse | inverse trigonometry | ☐ |
| trigonometry | hyperbolic | hyperbolic functions | ☐ |
| trigonometry | inverse_hyperbolic | inverse hyperbolic functions | ☐ |
| trigonometry | identities | trigonometric identities | ☐ |
| geometry | euclidean/planar | plane geometry | ☐ |
| geometry | euclidean/solid | solid geometry | ☐ |
| geometry | coordinate/cartesian | Cartesian geometry | ☐ |
| geometry | coordinate/polar | polar coordinates | ☐ |
| geometry | coordinate/cylindrical | cylindrical coordinates | ☐ |
| geometry | coordinate/spherical | spherical coordinates | ☐ |
| geometry | conics | conic sections | ☐ |
| geometry | transformations | geometric transformations | ☐ |
| geometry | differential | differential geometry | ☐ |
| geometry | computational | computational geometry | ☐ |
| calculus | limits | limit evaluation | ☐ |
| calculus | continuity | continuity checks | ☐ |
| calculus | differential | differentiation | ☐ |
| calculus | integral | integration | ☐ |
| calculus | multivariable | multivariable calculus | ☐ |
| calculus | vector | vector calculus | ☐ |
| calculus | series | calculus series | ☐ |
| calculus | differential_equations/ordinary | ordinary differential equations | ☐ |
| calculus | differential_equations/partial | partial differential equations | ☐ |
| number_theory | divisibility | divisibility properties | ☐ |
| number_theory | primes | prime numbers | ☐ |
| number_theory | factorization | integer factorization | ☐ |
| number_theory | modular | modular arithmetic | ☐ |
| number_theory | diophantine | integer equations | ☐ |
| discrete | logic | logical operations | ☐ |
| discrete | sets | set operations | ☐ |
| discrete | relations | relation properties | ☐ |
| discrete | graph_theory | graph algorithms | ☐ |
| discrete | boolean_algebra | Boolean algebra | ☐ |
| discrete | recurrence | recurrence relations | ☐ |
| discrete | combinatorics/counting | counting principles | ☐ |
| discrete | combinatorics/permutations | permutations | ☐ |
| discrete | combinatorics/combinations | combinations | ☐ |
| discrete | combinatorics/partitions | integer partitions | ☐ |
| probability | events | event probabilities | ☐ |
| probability | conditional | conditional probability | ☐ |
| probability | bayesian | Bayesian probability | ☐ |
| probability | random_variables | random variable properties | ☐ |
| probability | stochastic | stochastic processes | ☐ |
| probability | distributions/discrete | discrete distributions | ☐ |
| probability | distributions/continuous | continuous distributions | ☐ |
| statistics | descriptive | descriptive statistics | ☐ |
| statistics | inferential | statistical inference | ☐ |
| statistics | correlation | correlation measures | ☐ |
| statistics | regression | regression models | ☐ |
| statistics | sampling | sampling methods | ☐ |
| statistics | time_series | time series analysis | ☐ |
| analysis | real | real analysis | ☐ |
| analysis | complex | complex analysis | ☐ |
| analysis | functional | functional analysis | ☐ |
| analysis | harmonic | harmonic analysis | ☐ |
| analysis | measure | measure theory | ☐ |
| numerical | approximation | numerical approximation | ☐ |
| numerical | interpolation | interpolation | ☐ |
| numerical | root_finding | numerical root finding | ☐ |
| numerical | integration | numerical quadrature | ☐ |
| numerical | differentiation | numerical derivatives | ☐ |
| numerical | linear_solvers | linear system solvers | ☐ |
| numerical | error_analysis | numerical errors | ☐ |
| optimization | linear | linear optimization | ☐ |
| optimization | nonlinear | nonlinear optimization | ☐ |
| optimization | convex | convex optimization | ☐ |
| optimization | constrained | constrained optimization | ☐ |
| optimization | unconstrained | unconstrained optimization | ☐ |
| optimization | integer | integer optimization | ☐ |
| transforms | fourier | Fourier transforms | ☐ |
| transforms | laplace | Laplace transforms | ☐ |
| transforms | wavelet | wavelet transforms | ☐ |
| transforms | z_transform | Z transforms | ☐ |
| special_functions | gamma | gamma functions | ☐ |
| special_functions | beta | beta functions | ☐ |
| special_functions | bessel | Bessel functions | ☐ |
| special_functions | elliptic | elliptic integrals | ☐ |
| special_functions | zeta | zeta functions | ☐ |
| special_functions | orthogonal_polynomials | orthogonal polynomials | ☐ |
| topology | point_set | point-set topology | ☐ |
| topology | algebraic | algebraic topology | ☐ |
| topology | differential | differential topology | ☐ |
| topology | computational | computational topology | ☐ |

## function tracker

unimplemented function names are planned and may change. overlapping operations across modules may reuse a shared implementation.

table checkboxes are status symbols (edit the markdown to update them).

### arithmetic

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| basic | `add()` | addition | ☑ |
| basic | `subtract()` | subtraction | ☑ |
| basic | `abs()` | absolute value | ☑ |
| basic | `diff()` | absolute difference | ☑ |
| basic | `mul()` | multiplication | ☑ |
| basic | `mod()` | remainder | ☑ |
| basic | `div()` | division with conditional variant return type | ☑ |
| basic | `reciprocal()` | multiplicative inverse | ☑ |
| basic | `sgn()` | signum | ☑ |
| basic | `negate()` | additive inverse | ☑ |
| basic | `sigma()` | general summation | ☑ |
| basic | `pi()` | general product | ☑ |
| exponential | `exp()` | natural exponential | ☑ |
| exponential | `exp2()` | base-2 exponential | ☑ |
| exponential | `exp10()` | base-10 exponential | ☑ |
| exponential | `ln()` | natural logarithm | ☑ |
| exponential | `log()` | logarithm | ☑ |
| exponential | `log10()` | base-10 logarithm | ☑ |
| exponential | `log2()` | base-2 logarithm | ☑ |
| powers | `power()` | integer exponentiation | ☑ |
| powers | `power_d()` | real exponentiation | ☑ |
| powers | `square()` | second power | ☑ |
| powers | `cube()` | third power | ☑ |
| powers | `exponentSearch()` | shared exponent search helper | ☑ |
| powers | `hdpe()` | greatest exponent whose power does not exceed the target | ☑ |
| powers | `lpge()` | smallest exponent whose power meets or exceeds the target | ☑ |
| roots | `sqrt()` | square root | ☑ |
| roots | `cbrt()` | cube root | ☑ |
| roots | `nth_root()` | nth root | ☑ |
| rounding | `floor()` | floor calculation | ☑ |
| rounding | `ceil()` | ceil calculation | ☑ |
| rounding | `round()` | round calculation | ☑ |
| rounding | `trunc()` | trunc calculation | ☑ |
| rounding | `box()` | greatest integer function | ☑ |
| rounding | `frac()` | fractional part | ☑ |
| comparison | `min()` | binary and variadic numeric minimum | ☑ |
| comparison | `max()` | binary and variadic numeric maximum | ☑ |
| comparison | `clamp()` | clamp with global three-type promotion | ☑ |
| integer | `gcd()` | greatest common divisor | ☑ |
| integer | `lcm()` | least common multiple | ☑ |
| integer | `factorial()` | factorial calculation | ☑ |
| integer | `factorial_d()` | floating-point factorial calculation | ☑ |
| integer | `isPrime()` | check whether prime | ☑ |
| integer | `isEven()` | check whether even | ☑ |
| integer | `isOdd()` | check whether odd | ☑ |

### algebra

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| elementary | `simplify()` | simplify the input | ☐ |
| elementary | `expand()` | expand the input | ☐ |
| elementary | `evaluate()` | evaluate the input | ☐ |
| polynomials | `Polynomial()` | constructor and coefficient normalization | ☑ |
| polynomials | `normalize()` | remove redundant trailing zero coefficients | ☑ |
| polynomials | `split()` | split a polynomial at a coefficient index | ☑ |
| polynomials | `multiplyTwoSimplePolynomials()` | ordinary discrete convolution | ☑ |
| polynomials | `karatsuba()` | recursive Karatsuba multiplication | ☑ |
| polynomials | `horner()` | shared scalar evaluation and polynomial composition | ☑ |
| polynomials | `isFinite()` | finite-value classification | ☑ |
| polynomials | `padRootBound()` | conservative epsilon padding of a root bound | ☑ |
| polynomials | `cauchyRootBound()` | Cauchy root bound | ☑ |
| polynomials | `evaluateForRoots()` | scaled and reciprocal Horner evaluation for root isolation | ☑ |
| polynomials | `bisectRoot()` | sign-bracketed root refinement | ☑ |
| polynomials | `rootsLongDouble()` | recursive internal real-root isolation | ☑ |
| polynomials | `cast<U>()` | convert coefficient types | ☑ |
| polynomials | `shift(offset)` | shift coefficients by signed exponent offset | ☑ |
| polynomials | `insertBefore(index, value)` | insert one coefficient before an index | ☑ |
| polynomials | `insertBefore(index, count, value)` | insert repeated coefficients before an index | ☑ |
| polynomials | `insertAfter(index, value)` | insert one coefficient after an index | ☑ |
| polynomials | `insertAfter(index, count, value)` | insert repeated coefficients after an index | ☑ |
| polynomials | `differentiate()` | polynomial derivative | ☑ |
| polynomials | `integral(constant)` | indefinite integral with optional constant and promotion | ☑ |
| polynomials | `integral(ll, ul)` | definite integral with scalar promotion | ☑ |
| polynomials | `antiDerivative(constant)` | alias for indefinite integral | ☑ |
| polynomials | `add()` | polynomial addition | ☑ |
| polynomials | `subtract()` | polynomial subtraction | ☑ |
| polynomials | `multiply()` | automatic convolution or Karatsuba selection | ☑ |
| polynomials | `divmod()` | long division returning a promoted quotient and remainder | ☑ |
| polynomials | `divide()` | promoted polynomial quotient | ☑ |
| polynomials | `mod()` | promoted polynomial remainder | ☑ |
| polynomials | `operator+` | polynomial addition operator | ☑ |
| polynomials | `operator+=` | compound addition | ☑ |
| polynomials | `operator-` | polynomial subtraction operator | ☑ |
| polynomials | `operator-=` | compound subtraction | ☑ |
| polynomials | `operator*` | polynomial multiplication operator | ☑ |
| polynomials | `operator*=` | compound multiplication | ☑ |
| polynomials | `operator/` | promoted polynomial division operator | ☑ |
| polynomials | `operator/=` | compound division with promotion rejection | ☑ |
| polynomials | `operator%` | promoted polynomial remainder operator | ☑ |
| polynomials | `operator%=` | compound remainder with promotion rejection | ☑ |
| polynomials | `monic()` | normalize a nonzero polynomial to leading coefficient one | ☑ |
| polynomials | `gcd()` | monic polynomial greatest common divisor | ☑ |
| polynomials | `lcm()` | monic polynomial least common multiple | ☑ |
| polynomials | `power()` | non-negative integer polynomial exponentiation | ☑ |
| polynomials | `roots()` | approximate real roots in ascending order, with multiplicity | ☑ |
| polynomials | `evaluate()` | polynomial scalar evaluation using Horner's method | ☑ |
| polynomials | `compose()` | polynomial composition | ☑ |
| polynomials | `getCoefficient()` | coefficient retrieval with zero outside the stored range | ☑ |
| polynomials | `operator[]` | coefficient retrieval operator | ☑ |
| polynomials | `degree()` | polynomial degree with optional zero-polynomial result | ☑ |
| polynomials | `isZero()` | zero polynomial detection | ☑ |
| equations | `solve_linear()` | solve linear calculation | ☐ |
| equations | `solve_quadratic()` | solve quadratic calculation | ☐ |
| equations | `solve_cubic()` | solve cubic calculation | ☐ |
| inequalities | `solve_linear_inequality()` | solve linear inequality calculation | ☐ |
| inequalities | `solve_quadratic_inequality()` | solve quadratic inequality calculation | ☐ |
| complex | `add()` | addition | ☐ |
| complex | `subtract()` | subtraction | ☐ |
| complex | `multiply()` | multiply calculation | ☐ |
| complex | `divide()` | divide calculation | ☐ |
| complex | `conjugate()` | conjugate calculation | ☐ |
| complex | `magnitude()` | magnitude calculation | ☐ |
| complex | `argument()` | argument calculation | ☐ |
| sequences | `arithmetic_term()` | arithmetic term calculation | ☐ |
| sequences | `geometric_term()` | geometric term calculation | ☐ |
| series | `arithmeticSum()` | finite arithmetic progression sum from first term and difference | ☑ |
| series | `arithmeticSumFromTerms()` | finite arithmetic progression sum from endpoints with conditional scalar promotion | ☑ |
| series | `geometricSum()` | finite geometric progression sum by iterative summation by squaring | ☑ |
| series | `infiniteGeometricSum()` | convergent infinite geometric progression sum | ☑ |
| linear/matrices | `add()` | addition | ☐ |
| linear/matrices | `subtract()` | subtraction | ☐ |
| linear/matrices | `multiply()` | multiply calculation | ☐ |
| linear/matrices | `transpose()` | transpose calculation | ☐ |
| linear/matrices | `inverse()` | inverse calculation | ☐ |
| linear/matrices | `rank()` | rank calculation | ☐ |
| linear/matrices | `trace()` | trace calculation | ☐ |
| linear/determinants | `determinant()` | determinant calculation | ☐ |
| linear/determinants | `minor()` | minor calculation | ☐ |
| linear/determinants | `cofactor()` | cofactor calculation | ☐ |
| linear/vectors | `add()` | addition | ☐ |
| linear/vectors | `subtract()` | subtraction | ☐ |
| linear/vectors | `dot()` | dot calculation | ☐ |
| linear/vectors | `cross()` | cross calculation | ☐ |
| linear/vectors | `norm()` | norm calculation | ☐ |
| linear/vectors | `normalize()` | normalize the input | ☐ |
| linear/vector_spaces | `span()` | span calculation | ☐ |
| linear/vector_spaces | `basis()` | basis calculation | ☐ |
| linear/vector_spaces | `dimension()` | dimension calculation | ☐ |
| linear/vector_spaces | `is_independent()` | check whether independent | ☐ |
| linear/eigenvalues | `eigenvalues()` | eigenvalues calculation | ☐ |
| linear/eigenvalues | `eigenvectors()` | eigenvectors calculation | ☐ |
| linear/decompositions | `lu()` | LU decomposition | ☐ |
| linear/decompositions | `qr()` | QR decomposition | ☐ |
| linear/decompositions | `cholesky()` | cholesky calculation | ☐ |
| linear/decompositions | `svd()` | singular value decomposition | ☐ |
| abstract/groups | `is_group()` | check whether group | ☐ |
| abstract/groups | `order()` | order calculation | ☐ |
| abstract/groups | `inverse()` | inverse calculation | ☐ |
| abstract/rings | `is_ring()` | check whether ring | ☐ |
| abstract/rings | `is_unit()` | check whether unit | ☐ |
| abstract/fields | `is_field()` | check whether field | ☐ |
| abstract/fields | `inverse()` | inverse calculation | ☐ |
| abstract/modules | `is_module()` | check whether module | ☐ |
| abstract/modules | `span()` | span calculation | ☐ |

### trigonometry

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| angles | `deg_to_rad()` | deg to rad calculation | ☐ |
| angles | `rad_to_deg()` | rad to deg calculation | ☐ |
| angles | `normalize_angle()` | normalize angle calculation | ☐ |
| circular | `sin()` | sin calculation | ☐ |
| circular | `cos()` | cos calculation | ☐ |
| circular | `tan()` | tan calculation | ☐ |
| circular | `cot()` | cot calculation | ☐ |
| circular | `sec()` | sec calculation | ☐ |
| circular | `csc()` | csc calculation | ☐ |
| inverse | `asin()` | asin calculation | ☐ |
| inverse | `acos()` | acos calculation | ☐ |
| inverse | `atan()` | atan calculation | ☐ |
| inverse | `atan2()` | atan2 calculation | ☐ |
| inverse | `acot()` | acot calculation | ☐ |
| inverse | `asec()` | asec calculation | ☐ |
| inverse | `acsc()` | acsc calculation | ☐ |
| hyperbolic | `sinh()` | sinh calculation | ☐ |
| hyperbolic | `cosh()` | cosh calculation | ☐ |
| hyperbolic | `tanh()` | tanh calculation | ☐ |
| hyperbolic | `coth()` | coth calculation | ☐ |
| hyperbolic | `sech()` | sech calculation | ☐ |
| hyperbolic | `csch()` | csch calculation | ☐ |
| inverse_hyperbolic | `asinh()` | asinh calculation | ☐ |
| inverse_hyperbolic | `acosh()` | acosh calculation | ☐ |
| inverse_hyperbolic | `atanh()` | atanh calculation | ☐ |
| inverse_hyperbolic | `acoth()` | acoth calculation | ☐ |
| inverse_hyperbolic | `asech()` | asech calculation | ☐ |
| inverse_hyperbolic | `acsch()` | acsch calculation | ☐ |
| identities | `double_angle()` | double angle calculation | ☐ |
| identities | `half_angle()` | half angle calculation | ☐ |
| identities | `sum_to_product()` | sum to product calculation | ☐ |
| identities | `product_to_sum()` | product to sum calculation | ☐ |

### geometry

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| euclidean/planar | `distance()` | distance calculation | ☐ |
| euclidean/planar | `triangle_area()` | triangle area calculation | ☐ |
| euclidean/planar | `circle_area()` | circle area calculation | ☐ |
| euclidean/planar | `polygon_area()` | polygon area calculation | ☐ |
| euclidean/planar | `perimeter()` | perimeter calculation | ☐ |
| euclidean/solid | `sphere_volume()` | sphere volume calculation | ☐ |
| euclidean/solid | `cylinder_volume()` | cylinder volume calculation | ☐ |
| euclidean/solid | `cone_volume()` | cone volume calculation | ☐ |
| euclidean/solid | `surface_area()` | surface area calculation | ☐ |
| coordinate/cartesian | `distance()` | distance calculation | ☐ |
| coordinate/cartesian | `midpoint()` | midpoint calculation | ☐ |
| coordinate/cartesian | `slope()` | slope calculation | ☐ |
| coordinate/polar | `to_cartesian()` | to cartesian calculation | ☐ |
| coordinate/polar | `from_cartesian()` | from cartesian calculation | ☐ |
| coordinate/cylindrical | `to_cartesian()` | to cartesian calculation | ☐ |
| coordinate/cylindrical | `from_cartesian()` | from cartesian calculation | ☐ |
| coordinate/spherical | `to_cartesian()` | to cartesian calculation | ☐ |
| coordinate/spherical | `from_cartesian()` | from cartesian calculation | ☐ |
| conics | `eccentricity()` | eccentricity calculation | ☐ |
| conics | `focus()` | focus calculation | ☐ |
| conics | `directrix()` | directrix calculation | ☐ |
| transformations | `translate()` | translate the input | ☐ |
| transformations | `rotate()` | rotate the input | ☐ |
| transformations | `scale()` | scale the input | ☐ |
| transformations | `reflect()` | reflect the input | ☐ |
| differential | `curvature()` | curvature calculation | ☐ |
| differential | `torsion()` | torsion calculation | ☐ |
| differential | `arc_length()` | arc length calculation | ☐ |
| computational | `orientation()` | orientation calculation | ☐ |
| computational | `convex_hull()` | convex hull calculation | ☐ |
| computational | `intersection()` | intersection calculation | ☐ |

### calculus

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| limits | `limit()` | limit calculation | ☐ |
| limits | `left_limit()` | left limit calculation | ☐ |
| limits | `right_limit()` | right limit calculation | ☐ |
| continuity | `is_continuous()` | check whether continuous | ☐ |
| differential | `derivative()` | derivative calculation | ☐ |
| differential | `nth_derivative()` | nth derivative calculation | ☐ |
| integral | `integrate()` | integrate the input | ☐ |
| integral | `definite_integral()` | definite integral calculation | ☐ |
| multivariable | `partial_derivative()` | partial derivative calculation | ☐ |
| multivariable | `gradient()` | gradient calculation | ☐ |
| multivariable | `hessian()` | hessian calculation | ☐ |
| multivariable | `jacobian()` | jacobian calculation | ☐ |
| vector | `divergence()` | divergence calculation | ☐ |
| vector | `curl()` | curl calculation | ☐ |
| vector | `line_integral()` | line integral calculation | ☐ |
| vector | `surface_integral()` | surface integral calculation | ☐ |
| series | `taylor()` | taylor calculation | ☐ |
| series | `maclaurin()` | maclaurin calculation | ☐ |
| differential_equations/ordinary | `solve_ode()` | solve ode calculation | ☐ |
| differential_equations/ordinary | `euler()` | euler calculation | ☐ |
| differential_equations/ordinary | `rk4()` | fourth-order Runge–Kutta method | ☐ |
| differential_equations/partial | `solve_pde()` | solve pde calculation | ☐ |
| differential_equations/partial | `finite_difference()` | finite difference calculation | ☐ |

### number_theory

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| divisibility | `is_divisible()` | check whether divisible | ☐ |
| divisibility | `divisors()` | divisors calculation | ☐ |
| divisibility | `gcd()` | greatest common divisor | ☐ |
| divisibility | `lcm()` | least common multiple | ☐ |
| primes | `is_prime()` | check whether prime | ☐ |
| primes | `sieve()` | sieve calculation | ☐ |
| primes | `next_prime()` | next prime calculation | ☐ |
| factorization | `prime_factors()` | prime factors calculation | ☐ |
| factorization | `factorize()` | factorize the input | ☐ |
| modular | `mod_add()` | mod add calculation | ☐ |
| modular | `mod_mul()` | mod mul calculation | ☐ |
| modular | `mod_pow()` | mod pow calculation | ☐ |
| modular | `mod_inverse()` | mod inverse calculation | ☐ |
| diophantine | `extended_gcd()` | extended gcd calculation | ☐ |
| diophantine | `solve_linear_diophantine()` | solve linear diophantine calculation | ☐ |

### discrete

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| logic | `logical_and()` | logical and calculation | ☐ |
| logic | `logical_or()` | logical or calculation | ☐ |
| logic | `logical_not()` | logical not calculation | ☐ |
| logic | `implies()` | implies calculation | ☐ |
| sets | `union()` | union calculation | ☐ |
| sets | `intersection()` | intersection calculation | ☐ |
| sets | `difference()` | difference calculation | ☐ |
| sets | `is_subset()` | check whether subset | ☐ |
| relations | `is_reflexive()` | check whether reflexive | ☐ |
| relations | `is_symmetric()` | check whether symmetric | ☐ |
| relations | `is_transitive()` | check whether transitive | ☐ |
| graph_theory | `bfs()` | breadth-first search | ☐ |
| graph_theory | `dfs()` | depth-first search | ☐ |
| graph_theory | `shortest_path()` | shortest path calculation | ☐ |
| boolean_algebra | `nand()` | nand calculation | ☐ |
| boolean_algebra | `nor()` | nor calculation | ☐ |
| boolean_algebra | `xor()` | xor calculation | ☐ |
| boolean_algebra | `xnor()` | xnor calculation | ☐ |
| recurrence | `evaluate_recurrence()` | evaluate recurrence calculation | ☐ |
| combinatorics/counting | `sum_rule()` | sum rule calculation | ☐ |
| combinatorics/counting | `product_rule()` | product rule calculation | ☐ |
| combinatorics/permutations | `npr()` | number of permutations | ☐ |
| combinatorics/permutations | `permutations()` | permutations calculation | ☐ |
| combinatorics/combinations | `ncr()` | number of combinations | ☐ |
| combinatorics/combinations | `combinations()` | combinations calculation | ☐ |
| combinatorics/partitions | `partitions()` | partitions calculation | ☐ |
| combinatorics/partitions | `partition_count()` | partition count calculation | ☐ |

### probability

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| events | `probability()` | probability calculation | ☐ |
| events | `complement()` | complement calculation | ☐ |
| events | `union_probability()` | union probability calculation | ☐ |
| conditional | `conditional_probability()` | conditional probability calculation | ☐ |
| conditional | `is_independent()` | check whether independent | ☐ |
| bayesian | `bayes()` | bayes calculation | ☐ |
| bayesian | `posterior()` | posterior calculation | ☐ |
| random_variables | `expectation()` | expectation calculation | ☐ |
| random_variables | `variance()` | variance calculation | ☐ |
| random_variables | `moment()` | moment calculation | ☐ |
| stochastic | `transition_probability()` | transition probability calculation | ☐ |
| stochastic | `stationary_distribution()` | stationary distribution calculation | ☐ |
| distributions/discrete | `bernoulli()` | bernoulli calculation | ☐ |
| distributions/discrete | `binomial()` | binomial calculation | ☐ |
| distributions/discrete | `poisson()` | poisson calculation | ☐ |
| distributions/continuous | `normal()` | normal calculation | ☐ |
| distributions/continuous | `uniform()` | uniform calculation | ☐ |
| distributions/continuous | `exponential()` | exponential calculation | ☐ |

### statistics

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| descriptive | `mean()` | mean calculation | ☐ |
| descriptive | `median()` | median calculation | ☐ |
| descriptive | `mode()` | mode calculation | ☐ |
| descriptive | `variance()` | variance calculation | ☐ |
| descriptive | `stddev()` | stddev calculation | ☐ |
| descriptive | `quantile()` | quantile calculation | ☐ |
| inferential | `confidence_interval()` | confidence interval calculation | ☐ |
| inferential | `t_test()` | t test calculation | ☐ |
| inferential | `z_test()` | z test calculation | ☐ |
| correlation | `pearson()` | pearson calculation | ☐ |
| correlation | `spearman()` | spearman calculation | ☐ |
| correlation | `covariance()` | covariance calculation | ☐ |
| regression | `linear_regression()` | linear regression calculation | ☐ |
| regression | `polynomial_regression()` | polynomial regression calculation | ☐ |
| sampling | `random_sample()` | random sample calculation | ☐ |
| sampling | `stratified_sample()` | stratified sample calculation | ☐ |
| time_series | `moving_average()` | moving average calculation | ☐ |
| time_series | `autocorrelation()` | autocorrelation calculation | ☐ |

### analysis

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| real | `supremum()` | supremum calculation | ☐ |
| real | `infimum()` | infimum calculation | ☐ |
| real | `is_convergent()` | check whether convergent | ☐ |
| complex | `complex_derivative()` | complex derivative calculation | ☐ |
| complex | `contour_integral()` | contour integral calculation | ☐ |
| complex | `residue()` | residue calculation | ☐ |
| functional | `norm()` | norm calculation | ☐ |
| functional | `inner_product()` | inner product calculation | ☐ |
| functional | `operator_norm()` | operator norm calculation | ☐ |
| harmonic | `fourier_coefficients()` | fourier coefficients calculation | ☐ |
| harmonic | `convolution()` | convolution calculation | ☐ |
| measure | `measure()` | measure calculation | ☐ |
| measure | `lebesgue_integral()` | lebesgue integral calculation | ☐ |

### numerical

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| approximation | `approximate()` | approximate the input | ☐ |
| approximation | `least_squares()` | least squares calculation | ☐ |
| interpolation | `linear_interpolate()` | linear interpolate calculation | ☐ |
| interpolation | `lagrange()` | lagrange calculation | ☐ |
| interpolation | `newton_interpolate()` | newton interpolate calculation | ☐ |
| interpolation | `spline()` | spline calculation | ☐ |
| root_finding | `bisection()` | bisection calculation | ☐ |
| root_finding | `newton_raphson()` | newton raphson calculation | ☐ |
| root_finding | `secant()` | secant calculation | ☐ |
| integration | `trapezoidal()` | trapezoidal calculation | ☐ |
| integration | `simpson()` | simpson calculation | ☐ |
| integration | `gaussian_quadrature()` | gaussian quadrature calculation | ☐ |
| differentiation | `forward_difference()` | forward difference calculation | ☐ |
| differentiation | `backward_difference()` | backward difference calculation | ☐ |
| differentiation | `central_difference()` | central difference calculation | ☐ |
| linear_solvers | `gaussian_elimination()` | gaussian elimination calculation | ☐ |
| linear_solvers | `jacobi()` | jacobi calculation | ☐ |
| linear_solvers | `gauss_seidel()` | gauss seidel calculation | ☐ |
| error_analysis | `absolute_error()` | absolute error calculation | ☐ |
| error_analysis | `relative_error()` | relative error calculation | ☐ |

### optimization

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| linear | `simplex()` | simplex calculation | ☐ |
| nonlinear | `newton_optimize()` | newton optimize calculation | ☐ |
| convex | `is_convex()` | check whether convex | ☐ |
| convex | `convex_minimize()` | convex minimize calculation | ☐ |
| constrained | `lagrange_multipliers()` | lagrange multipliers calculation | ☐ |
| constrained | `penalty_method()` | penalty method calculation | ☐ |
| unconstrained | `gradient_descent()` | gradient descent calculation | ☐ |
| unconstrained | `bfgs()` | BFGS optimization | ☐ |
| integer | `branch_and_bound()` | branch and bound calculation | ☐ |

### transforms

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| fourier | `dft()` | discrete Fourier transform | ☐ |
| fourier | `idft()` | inverse discrete Fourier transform | ☐ |
| fourier | `fft()` | fast Fourier transform | ☐ |
| fourier | `ifft()` | inverse fast Fourier transform | ☐ |
| laplace | `laplace()` | laplace calculation | ☐ |
| laplace | `inverse_laplace()` | inverse laplace calculation | ☐ |
| wavelet | `dwt()` | dwt calculation | ☐ |
| wavelet | `idwt()` | idwt calculation | ☐ |
| z_transform | `z_transform()` | z transform calculation | ☐ |
| z_transform | `inverse_z_transform()` | inverse z transform calculation | ☐ |

### special_functions

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| gamma | `gamma()` | gamma calculation | ☐ |
| gamma | `log_gamma()` | log gamma calculation | ☐ |
| beta | `beta()` | beta calculation | ☐ |
| beta | `incomplete_beta()` | incomplete beta calculation | ☐ |
| bessel | `bessel_j()` | bessel j calculation | ☐ |
| bessel | `bessel_y()` | bessel y calculation | ☐ |
| bessel | `bessel_i()` | bessel i calculation | ☐ |
| bessel | `bessel_k()` | bessel k calculation | ☐ |
| elliptic | `elliptic_k()` | elliptic k calculation | ☐ |
| elliptic | `elliptic_e()` | elliptic e calculation | ☐ |
| zeta | `zeta()` | zeta calculation | ☐ |
| orthogonal_polynomials | `legendre()` | legendre calculation | ☐ |
| orthogonal_polynomials | `hermite()` | hermite calculation | ☐ |
| orthogonal_polynomials | `laguerre()` | laguerre calculation | ☐ |
| orthogonal_polynomials | `chebyshev()` | chebyshev calculation | ☐ |

### topology

| submodule | function | desc | implement_check |
| --- | --- | --- | :---: |
| point_set | `closure()` | closure calculation | ☐ |
| point_set | `interior()` | interior calculation | ☐ |
| point_set | `boundary()` | boundary calculation | ☐ |
| point_set | `is_open()` | check whether open | ☐ |
| algebraic | `euler_characteristic()` | euler characteristic calculation | ☐ |
| algebraic | `betti_numbers()` | betti numbers calculation | ☐ |
| differential | `jacobian_rank()` | jacobian rank calculation | ☐ |
| differential | `is_regular_point()` | check whether regular point | ☐ |
| computational | `persistent_homology()` | persistent homology calculation | ☐ |
| computational | `simplicial_complex()` | simplicial complex calculation | ☐ |
