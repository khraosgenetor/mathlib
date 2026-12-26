# mathlib
[![License: MPL 2.0](https://img.shields.io/badge/License-MPL_2.0-blue.svg)](LICENSE.md)

a c++ mathematical library, written from scratch. the aim is to implement mathematical functions without relying on `<cmath>` for the core implementations.

currently under development.

## license

mathlib is licensed under the Mozilla Public License 2.0 (MPL-2.0).

the library can be used, modified and distributed for both personal and commercial purposes, subject to the terms of the license.

see [LICENSE.md](LICENSE.md) for the full licensing terms.

## implementation tracker

`[x]` / ☑ = implemented; `[ ]` / ☐ = pending; ◐ = partially implemented. implementation does not mean tested or numerically complete.

- [x] arithmetic runtime testing (931/931 passed)
- [x] arithmetic implementation and Doxygen documentation (45/45)
- [x] core compile-time testing (80/80 passed)
- [x] core negative compilation testing (3/3 passed)
- [x] initial algebra polynomial implementation and doxygen documentation (20 implemented entries)
- [x] algebra runtime testing (565,674/565,674 ordinary checks passed)
- [ ] complete the polynomial submodule
- [ ] resolve polynomial floating-point stability and division type restrictions
- [ ] numeric promotion integration across existing functions
- [ ] variadic numeric promotion
- [ ] standardized NaN, infinity, and signed-zero handling
- [x] arithmetic undefined-behaviour and float-cast-overflow sanitizer testing on GCC
- [ ] additional sanitizer testing
- [ ] cross-platform and cross-compiler testing
- [ ] comprehensive numerical and edge-case testing
- [ ] performance and numerical stability benchmarking

implemented functions: 65/368 (17.66%)

arithmetic implementation: 45/45 (100%)

algebra implementation: 20/82 (24.39%)

polynomials implementation: 20/28 (71.43%)

the arithmetic implementation count includes 44 user-facing functions and the shared `exponentSearch()` helper. the polynomial count includes 16 public entries (the constructor, ordinary member functions and operator overloads) and 4 private helpers. the tracker was expanded from the original 7 planned polynomial entries to 28 current entries; advanced features not yet listed are not included in the denominator.

total verified checks: 566,688/566,688 (100% of the ordinary suite)

verification breakdown: 931 arithmetic runtime checks, 565,674 algebra runtime checks, 80 core compile-time checks, and 3 core negative compilation checks.

verification figures reflect checks rerun using GCC in c++17 mode, including the 40 numerical-stability regression checks. the arithmetic suite also passes undefined-behaviour and float-cast-overflow sanitizer checks. all six ordinary ctest targets passed after the polynomial division update on the current gcc development environment. the algebra stress mode is separate from the ordinary suite: floating-point cancellation in Karatsuba multiplication and the exact-zero division guard are known issues reproduced in an isolated implementation check. cross-platform and additional sanitizer testing remain pending.

see [known limitations](limitations/README.md) for module-specific limitations, testing details, and pending improvements.

### arithmetic testing status

| submodule | implemented | tests passed | tests failed |
| --- | ---: | ---: | ---: |
| basic | 12/12 | 68 | 0 |
| exponential | 7/7 | 147 | 0 |
| powers | 7/7 | 183 | 0 |
| roots | 3/3 | 82 | 0 |
| rounding | 6/6 | 150 | 0 |
| comparison | 3/3 | 130 | 0 |
| integer | 7/7 | 171 | 0 |
| total | 45/45 | 931 | 0 |

### algebra testing status

| submodule | implemented | tests passed | tests failed |
| --- | ---: | ---: | ---: |
| polynomials | 20/28 | 565,674 | 0 |
| total | 20/82 | 565,674 | 0 |

these figures cover the ordinary suite in `tests/algebra.cpp`. the optional `--stress-fp` mode is excluded from the passing count. no other algebra submodule is implemented yet.

see [polynomial limitations](limitations/algebra/polynomials.md) for known restrictions.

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
  - [ ] polynomials (20/28; partially implemented)
  - [ ] equations
  - [ ] inequalities
  - [ ] complex
  - [ ] sequences
  - [ ] series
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
| algebra | polynomials | dense univariate polynomial operations | ◐ |
| algebra | equations | equation solving | ☐ |
| algebra | inequalities | inequality solving | ☐ |
| algebra | complex | complex arithmetic | ☐ |
| algebra | sequences | sequence operations | ☐ |
| algebra | series | finite series | ☐ |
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
| comparison | `min()` | min calculation | ☑ |
| comparison | `max()` | max calculation | ☑ |
| comparison | `clamp()` | clamp calculation | ☑ |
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
| polynomials | `evaluate()` | polynomial evaluation using Horner's method | ☑ |
| polynomials | `getCoefficient()` | coefficient retrieval with zero outside the stored range | ☑ |
| polynomials | `degree()` | polynomial degree with optional zero-polynomial result | ☑ |
| polynomials | `isZero()` | zero polynomial detection | ☑ |
| polynomials | `add()` | polynomial addition | ☑ |
| polynomials | `subtract()` | polynomial subtraction | ☑ |
| polynomials | `multiply()` | automatic multiplication algorithm selection | ☑ |
| polynomials | `divmod()` | polynomial long division returning quotient and remainder | ☑ |
| polynomials | `divide()` | polynomial quotient | ☑ |
| polynomials | `mod()` | polynomial remainder | ☑ |
| polynomials | `operator+` | polynomial addition operator | ☑ |
| polynomials | `operator-` | polynomial subtraction operator | ☑ |
| polynomials | `operator*` | polynomial multiplication operator | ☑ |
| polynomials | `operator/` | polynomial division operator | ☑ |
| polynomials | `operator%` | polynomial remainder operator | ☑ |
| polynomials | `differentiate()` | polynomial derivative | ☐ |
| polynomials | `integrate()` | polynomial antiderivative | ☐ |
| polynomials | `power()` | non-negative integer polynomial exponentiation | ☐ |
| polynomials | `compose()` | polynomial composition | ☐ |
| polynomials | `monic()` | normalize a nonzero polynomial to leading coefficient one | ☐ |
| polynomials | `gcd()` | polynomial greatest common divisor | ☐ |
| polynomials | `lcm()` | polynomial least common multiple | ☐ |
| polynomials | `roots()` | polynomial root finding | ☐ |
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
| series | `arithmetic_sum()` | arithmetic sum calculation | ☐ |
| series | `geometric_sum()` | geometric sum calculation | ☐ |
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