# polynomial limitations

## implementation status

| function | status | visibility |
|---|---|---|
| `Polynomial()` | implemented | public constructor |
| `normalize()` | implemented | private helper |
| `split()` | implemented | private helper |
| `multiplyTwoSimplePolynomials()` | implemented | private helper |
| `karatsuba()` | implemented | private helper |
| `evaluate()` | implemented | public |
| `getCoefficient()` | implemented | public |
| `degree()` | implemented | public |
| `isZero()` | implemented | public |
| `add()` | implemented | public |
| `subtract()` | implemented | public |
| `multiply()` | implemented | public |
| `divmod()` | implemented | public |
| `divide()` | implemented | public |
| `mod()` | implemented | public |
| `operator+` | implemented | public operator |
| `operator-` | implemented | public operator |
| `operator*` | implemented | public operator |
| `operator/` | implemented | public operator |
| `operator%` | implemented | public operator |
| `differentiate()` | pending | planned |
| `integrate()` | pending | planned |
| `power()` | pending | planned |
| `compose()` | pending | planned |
| `monic()` | pending | planned |
| `gcd()` | pending | planned |
| `lcm()` | pending | planned |
| `roots()` | pending | planned |

implementation: 20/28 (71.43%)

the count includes 16 public entries (one constructor, ten named member functions and five operator overloads) and four private helpers. the remaining eight entries are pending. factorization, interpolation, extended gcd and FFT/NTT multiplication are later plans and are not included in the current denominator.

## general limitations

- `Polynomial<T>` represents a dense univariate polynomial with non-negative integer exponents.
- coefficients are stored in ascending order of exponent; a zero polynomial is represented by a single zero coefficient.
- coefficients and evaluation arguments use type T; mixed-type promotion and cross-type arithmetic are not implemented.
- type validation relies on `mathlib::is_numeric_v<T>`; boolean and non-numeric coefficient types are rejected.
- arithmetic overflow and underflow are not checked.
- signed integer overflow may result in undefined behaviour; unsigned arithmetic may wrap around.
- reserve, size arithmetic and allocation limits are not comprehensively validated.
- floating-point precision depends on the coefficient type; non-finite inputs and signed zero are not standardized.
- normalization uses exact equality with zero, not a tolerance.
- sparse, multivariate, Laurent and arbitrary-precision polynomials are not supported.
- the zero polynomial's degree is represented using `std::nullopt` rather than a numeric sentinel.
- algorithms assume the coefficient vector satisfies the class invariants; use of moved-from objects is not verified.

in the complexities below, n and m represent the two operands' stored coefficient counts. fixed-size coefficient arithmetic is assumed to take constant time. reported space includes result storage unless noted otherwise.

## Polynomial()

### supported behaviour

- constructs a polynomial from a coefficient vector.
- converts an empty vector to the zero polynomial.
- removes trailing zero coefficients while preserving zeros at lower exponents.

### known limitations

- the coefficient vector is passed by value and copied into the object.
- implicit conversions from a compatible coefficient vector are allowed by the current constructor.
- trailing floating-point coefficients are removed only when exactly equal to zero.
- allocation failure and large coefficient counts are not handled specially.

### complexity

- time: O(n)
- space: O(n)

## normalize()

### supported behaviour

- removes trailing zero coefficients in place without copying the vector.
- preserves one coefficient for the zero polynomial.
- shared by the constructor and polynomial long division.

### known limitations

- requires a nonempty coefficient vector.
- does not classify small floating-point values as zero.
- does not sanitize NaN or infinity.

### complexity

- best-case time: O(1)
- worst-case time: O(n)
- auxiliary space: O(1)

## split()

### supported behaviour

- splits a polynomial into a lower and upper part at a common exponent offset k.
- returns two normalized polynomials as a pair.
- clamps the local split position to the coefficient count; an empty part becomes the zero polynomial.

### known limitations

- allocates separate coefficient vectors and copies their entries.
- splitting very small or highly unbalanced inputs may introduce additional allocation overhead.
- the caller must retain the original split offset when reconstructing the polynomial.

### complexity

- time: O(n)
- space: O(n)

## getCoefficient()

### supported behaviour

- returns the coefficient corresponding to the requested exponent.
- returns zero if the exponent is beyond the stored coefficient range.

### known limitations

- the exponent parameter is std::size_t, not a signed exponent type.
- negative exponents are not part of the ordinary polynomial representation.
- no tolerance is applied to the returned coefficient.

### complexity

- time: O(1)
- auxiliary space: O(1)

## degree()

### supported behaviour

- returns the greatest stored nonzero exponent.
- returns zero for a nonzero constant polynomial.
- returns std::nullopt for the zero polynomial.

### known limitations

- the operation relies on normalized coefficient storage.
- floating-point residual coefficients may increase the reported degree even when the ideal mathematical coefficient is zero.

### complexity

- time: O(1)
- auxiliary space: O(1)

## isZero()

### known limitations

- the operation relies on the canonical single-zero representation.
- checks equality with zero exactly; near-zero floating-point coefficients are not treated as zero.

### complexity

- time: O(1)
- auxiliary space: O(1)

## evaluate()

### supported behaviour

- evaluates a polynomial using Horner's method.
- traverses coefficients from the highest degree to the constant term.
- a polynomial of degree n - 1 requires n - 1 multiplications and n - 1 additions for n stored coefficients.

### known limitations

- the evaluation argument and return value use the same coefficient type T.
- evaluating an integer-coefficient polynomial at a fractional argument may truncate the argument during implicit conversion.
- intermediate values may overflow or underflow.
- floating-point rounding and cancellation may affect the evaluated value.
- compensated or extended-precision evaluation is not implemented.

### complexity

- time: O(n)
- auxiliary space: O(1)

## add()

### supported behaviour

- adds corresponding coefficients, treating missing coefficients as zero.
- returns a normalized polynomial without modifying either operand.

### known limitations

- coefficient addition is performed using the existing type T and standard c++ arithmetic rules.
- signed integer overflow, unsigned wrapping, and floating-point loss of precision are unchecked.

### complexity

- time: O(max(n,m))
- space: O(max(n,m))

## subtract()

### supported behaviour

- subtracts corresponding coefficients, treating missing coefficients as zero.
- leading coefficient cancellation may reduce the degree.

### known limitations

- inherits the type and range restrictions of addition.
- negative coefficient results may wrap around for unsigned coefficient types.
- subtraction of nearly equal floating-point coefficients may cause cancellation.

### complexity

- time: O(max(n,m))
- space: O(max(n,m))

## multiplyTwoSimplePolynomials()

### supported behaviour

- uses ordinary discrete convolution.
- each coefficient product is accumulated at the sum of the two coefficient indices.
- allocates n + m - 1 coefficients for nonzero operands.
- returns zero immediately if either operand is zero.

### known limitations

- quadratic time for similarly sized operands.
- intermediate products and accumulations may overflow or lose precision.

### complexity

- best-case time: O(1) when either operand is zero
- worst-case time: O(nm)
- output space: O(n+m)

## karatsuba()

### supported behaviour

- recursively splits both operands at a common index floor(max(n,m)/2).
- performs three smaller polynomial multiplications instead of four.
- reconstructs the product through offset-based coefficient accumulation.
- supports odd and unequal coefficient counts.
- recursive multiplication is dispatched through `multiply()`.

### known limitations

- the algebraic identity increases intermediate addition and subtraction work.
- intermediate coefficients can overflow even when the final product is representable.
- recursive splitting, temporary vectors, and normalization introduce allocation and copying overhead.
- the current crossover point is not benchmarked and may be slower than direct convolution for small or highly unbalanced inputs.
- subtraction of large, nearly equal floating-point products may cause severe cancellation.
- equal-sized asymptotic complexity does not imply optimal performance for every input shape.
- FFT and NTT alternatives are not implemented.

### known numerical regression

squaring the double-coefficient polynomial represented by `[1e16, 1]` should produce a middle coefficient of 2e16. an isolated test of the current Karatsuba implementation produced -1 instead, because the intermediate sums and subtractions lost the cross term.

the case is included in the optional `--stress-fp` test mode and is not counted among passing ordinary checks.

### complexity

- time for similarly sized nonzero operands: O(N^log2(3)), approximately O(N^1.585), where N is the larger coefficient count
- recursive combining work per call: linear in the participating vector lengths
- recursion depth for balanced inputs: O(log N)
- peak storage for balanced inputs: O(N), assuming sequential recursion

## multiply()

### supported behaviour

- returns zero immediately if either polynomial is zero.
- selects ordinary discrete convolution when either operand contains only one coefficient.
- selects recursive Karatsuba multiplication otherwise.

### known limitations

- inherits the limitations of both multiplication algorithms.
- selection is based on coefficient count alone rather than measured performance or numeric type.
- the threshold is currently one coefficient, not a calibrated crossover point.
- there is no floating-point fallback to convolution for ill-conditioned inputs.

### complexity

- best-case time: O(1) for zero operands
- constant-operand multiplication: O(max(n,m))
- similarly sized nonconstant operands: approximately O(N^1.585)

## divmod()

### supported behaviour

- performs polynomial long division and returns the quotient and remainder as a pair.
- calculates the quotient coefficient from the leading remainder and divisor coefficients.
- subtracts the scaled divisor at its appropriate exponent offset.
- normalizes the remainder in place after each successful iteration.
- returns a zero quotient and the original dividend if the dividend has smaller degree.
- division by the zero polynomial throws std::invalid_argument.
- throws std::domain_error if the leading remainder coefficient fails to become exactly zero.
- successful, representable arithmetic is intended to satisfy P = DQ + R with either R = 0 or degree(R) < degree(D).

### known limitations

- the quotient and remainder are restricted to the original coefficient type T.
- non-exact integral quotient coefficients are rejected by the leading-coefficient elimination guard, assuming no prior overflow.
- fractional integral results are not promoted to floating-point or rational coefficients.
- the exact-zero guard may reject mathematically valid floating-point divisions due to rounding.
- division of the minimum signed integer by negative one may result in undefined behaviour.
- unsigned arithmetic may wrap around during subtraction.
- overflow, underflow and non-finite input handling are not standardized.
- no fast polynomial division algorithm is implemented.

### known numerical regression

dividing the constant double-coefficient polynomial `[1.0]` by `[49.0]` can fail even though the quotient is mathematically valid. floating-point rounding prevented exact cancellation of the leading coefficient in an isolated implementation check, causing std::domain_error.

this case is included in the optional `--stress-fp` mode.

### complexity

- time: O((n-m+1)m) for n >= m, assuming constant-time coefficient arithmetic
- space: O(n), including the remainder copy and quotient storage
- when n < m, returning the dividend as the remainder requires O(n) copying

## divide()

### known limitations

- delegates to divmod() and discards the remainder.
- inherits all quotient type, numeric and domain restrictions from divmod().
- computing only the quotient still performs the full long division.

### complexity

- same as divmod()

## mod()

### known limitations

- delegates to divmod() and discards the quotient.
- computes a polynomial remainder, not component-wise scalar modulo.
- inherits all restrictions from divmod().
- separate calls to divide() and mod() duplicate the long division work; use divmod() when both results are needed.

### complexity

- same as divmod()

## operator overloads

| operator | delegated function | known limitations |
|---|---|---|
| `operator+` | `add()` | inherits addition limitations |
| `operator-` | `subtract()` | inherits subtraction limitations |
| `operator*` | `multiply()` | inherits multiplication limitations |
| `operator/` | `divide()` | inherits quotient limitations |
| `operator%` | `mod()` | inherits remainder limitations |

each overload has the same complexity as its delegated function. mixed-type and compound-assignment operator overloads are not implemented.

## testing coverage

- implemented entries: 20/28 (16 public entries and 4 private helpers).
- ordinary passing checks: 565,674/565,674.
- all six ordinary ctest targets passed on the current development environment.
- algebra target runtime: 2.10 seconds (debug build; not an algorithm benchmark).
- the suite includes deterministic randomized multiplication (1,323 input pairs) and division (512 input cases), independent reference convolution, quotient and remainder identity tests, normalization checks, operator tests and selected exception cases.
- coefficient types tested include int, unsigned int, long long, float and double.
- the optional floating-point stress cases are excluded from the ordinary passing count. both known numerical regressions were reproduced on an isolated copy; the stress mode has not been verified on the current repository build.

## pending functions

- `differentiate()`
- `integrate()`
- `power()`
- `compose()`
- `monic()`
- `gcd()`
- `lcm()`
- `roots()`

## pending improvements

- [x] canonical polynomial representation and normalization
- [x] Horner evaluation
- [x] convolution and recursive Karatsuba multiplication
- [x] polynomial long division and remainder
- [x] basic arithmetic operator overloads
- [x] initial deterministic and randomized runtime testing
- [x] selected zero-divisor and non-exact integer division tests
- [ ] mixed coefficient-type and evaluation-type promotion
- [ ] establish a fractional quotient and antiderivative return policy
- [ ] robust floating-point leading-coefficient elimination
- [ ] improve Karatsuba numerical stability
- [ ] calibrate multiplication thresholds with benchmarks
- [ ] check arithmetic and allocation-related overflow
- [ ] standardize NaN, infinity and signed-zero handling
- [ ] comprehensive numerical boundary and sanitizer testing on the repository
- [ ] cross-compiler and cross-platform testing
- [ ] FFT/NTT, extended gcd, factorization and interpolation

## navigation

[return to algebra limitations](README.md)

[return to limitations index](../README.md)