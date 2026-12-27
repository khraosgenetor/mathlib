# polynomial limitations

## implementation status

| function | status | visibility |
|---|---|---|
| `Polynomial()` | implemented | public constructor |
| `normalize()` | implemented | private helper |
| `split()` | implemented | private helper |
| `multiplyTwoSimplePolynomials()` | implemented | private helper |
| `karatsuba()` | implemented | private helper |
| `horner()` | implemented | private helper |
| `isFinite()` | implemented | private helper |
| `padRootBound()` | implemented | private helper |
| `cauchyRootBound()` | implemented | private helper |
| `evaluateForRoots()` | implemented | private helper |
| `bisectRoot()` | implemented | private helper |
| `rootsLongDouble()` | implemented | private helper |
| `cast<U>()` | implemented | public |
| `shift(offset)` | implemented | public |
| `insertBefore(index, value)` | implemented | public |
| `insertBefore(index, count, value)` | implemented | public |
| `insertAfter(index, value)` | implemented | public |
| `insertAfter(index, count, value)` | implemented | public |
| `differentiate()` | implemented | public |
| `integral(constant)` | implemented | public |
| `integral(ll, ul)` | implemented | public |
| `antiDerivative(constant)` | implemented | public |
| `add()` | implemented | public |
| `subtract()` | implemented | public |
| `multiply()` | implemented | public |
| `divmod()` | implemented | public |
| `divide()` | implemented | public |
| `mod()` | implemented | public |
| `operator+` | implemented | public operator |
| `operator+=` | implemented | public operator |
| `operator-` | implemented | public operator |
| `operator-=` | implemented | public operator |
| `operator*` | implemented | public operator |
| `operator*=` | implemented | public operator |
| `operator/` | implemented | public operator |
| `operator/=` | implemented | public operator |
| `operator%` | implemented | public operator |
| `operator%=` | implemented | public operator |
| `monic()` | implemented | public |
| `gcd()` | implemented | public |
| `lcm()` | implemented | public |
| `power()` | implemented | public |
| `roots()` | implemented | public |
| `evaluate()` | implemented | public |
| `compose()` | implemented | public |
| `getCoefficient()` | implemented | public |
| `operator[]` | implemented | public operator |
| `degree()` | implemented | public |
| `isZero()` | implemented | public |

implementation: 49/49 (100% of the current real-polynomial scope).

the count includes 38 public signatures (constructor, member functions, operator overloads) and 11 private helpers, representing 46 distinct names. the three extra signatures are the second overloads of insertBefore(), insertAfter() and integral(). complex roots, additional polynomial representations and later algorithms are excluded from this denominator.

## general limitations

- `Polynomial<T>` represents a dense univariate polynomial with non-negative integer exponents.
- coefficients are stored in ascending order of exponent; a zero polynomial is represented by a single zero coefficient.
- operands and public evaluation arguments use type T; cross-type arithmetic is not implemented. explicit cast<U>() is available, and division, integration, monic, gcd and lcm use conditional promotion.
- type validation relies on `mathlib::is_numeric_v<T>`; boolean and non-numeric coefficient types are rejected.
- arithmetic overflow and underflow are not universally checked; division, insertion, casting, integration and roots include selected checks.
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

- the coefficient vector is passed by value and moved into storage; lvalue arguments require a copy.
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
- general evaluate() is not compensated; internal root isolation uses long double and scaled reciprocal evaluation.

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
- the provisional crossover threshold is 32 coefficients in the shorter integral operand; performance for highly unbalanced inputs requires measurement.
- subtraction of large, nearly equal floating-point products can cause severe cancellation; public multiply() now avoids Karatsuba for floating-point inputs.
- equal-sized asymptotic complexity does not imply optimal performance for every input shape.
- FFT and NTT alternatives are not implemented.

### resolved regression

squaring the double-coefficient polynomial represented by `[1e16, 1]` previously produced -1 instead of 2e16 for the middle coefficient. cancellation in the Karatsuba cross term was responsible.

public floating-point multiplication now selects ordinary convolution, and the repository's optional stress test for this case passes. this avoids the specific Karatsuba cancellation mechanism, but general floating-point convolution can still round, cancel or overflow.

### complexity

- time for similarly sized nonzero operands: O(N^log2(3)), approximately O(N^1.585), where N is the larger coefficient count
- recursive combining work per call: linear in the participating vector lengths
- recursion depth for balanced inputs: O(log N)
- peak storage for balanced inputs: O(N), assuming sequential recursion

## multiply()

### supported behaviour

- returns zero immediately if either polynomial is zero.
- selects ordinary discrete convolution for floating-point coefficients.
- selects ordinary convolution for integral coefficients when the shorter operand has fewer than 32 stored coefficients.
- selects recursive Karatsuba otherwise; recursive products use the same dispatch.

### known limitations

- the threshold of 32 is provisional rather than benchmark-calibrated.
- highly unbalanced integral operands may benefit from different algorithm selection.
- ordinary floating-point convolution has quadratic time for balanced inputs; fast stable floating-point multiplication remains future work.
- intermediate arithmetic overflow and precision loss are not universally checked.
- no FFT/NTT implementation is provided.

### complexity

- best-case time: O(1) for zero operands
- convolution: O(nm), including floating-point operands
- constant-operand multiplication: O(max(n,m))
- similarly sized integral inputs using Karatsuba: approximately O(N^1.585)
- output storage: O(n+m); balanced sequential Karatsuba peak storage O(N)

## divmod()

### supported behaviour

- performs polynomial long division and returns a normalized quotient and remainder.
- integral inputs return a variant containing either a pair of Polynomial<T> or a pair of Polynomial<double>. both outputs share the selected coefficient type.
- floating-point inputs return an ordinary pair of Polynomial<T> and preserve T.
- if an integral quotient factor is fractional or checked integral multiplication/subtraction/division would overflow or wrap, restarts division using the original inputs promoted to double.
- division by the zero polynomial throws std::invalid_argument.
- for integral calculations, checks exact leading-coefficient elimination before normalization.
- for floating-point calculations, accepts a finite leading residual only when its absolute value divided by the original leading remainder magnitude is at most 8 times the coefficient type's machine epsilon.
- accepted floating-point leading residuals are explicitly set to zero; other remainder coefficients are preserved.
- returns zero quotient and the original dividend if the dividend has smaller degree.
- successful arithmetic is intended to approximate or satisfy P = DQ + R, with R = 0 or degree(R) < degree(D).

### known limitations

- promotion to double can lose precision for large integral coefficients; exact rational arithmetic is unavailable.
- floating-point cancellation tolerance is relative and provisional; it is not a global error bound for the quotient or remainder.
- excessive leading residuals, nonfinite leading residuals or scales, and zero scales throw std::domain_error.
- non-leading intermediate overflow, underflow and nonfinite coefficients are not comprehensively validated.
- division may reject valid but poorly scaled inputs when available precision cannot reliably eliminate the leading coefficient.
- no fast polynomial division algorithm is implemented.

### resolved regression

dividing the constant double-coefficient polynomial `[1.0]` by `[49.0]` previously threw std::domain_error because a tiny floating-point residual failed an exact-zero guard. the scale-aware leading-coefficient check now accepts the reproduced roundoff residual, and the repository stress test passes.

### complexity

- time: O((n-m+1)m) for n >= m, assuming constant-time coefficient arithmetic
- space: O(n), including the remainder copy and quotient storage
- promotion may restart the entire calculation once, adding conversions and another division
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
| `operator+` | `add()` | unchecked coefficient arithmetic |
| `operator-` | `subtract()` | unchecked coefficient arithmetic |
| `operator*` | `multiply()` | inherits multiplication limitations |
| `operator/` | `divide()` | may return a promoted variant |
| `operator%` | `mod()` | may return a promoted variant |
| `operator+=` | `add()` | modifies the original polynomial |
| `operator-=` | `subtract()` | modifies the original polynomial |
| `operator*=` | `multiply()` | modifies the original polynomial |
| `operator/=` | `divide()` | throws std::domain_error if promotion is required |
| `operator%=` | `mod()` | throws std::domain_error if promotion is required |
| `operator[]` | `getCoefficient()` | read-only coefficient access; out-of-range returns zero |

each overload inherits the complexity of its underlying operation. compound assignments return a reference to the updated polynomial. failed compound division or remainder leaves the original operand unchanged. mixed-coefficient-type operator overloads are not implemented.

## cast<U>()

- explicitly converts every coefficient into Polynomial<U>; the source remains unchanged.
- checks representable integer ranges, rejecting negative signed integral values converted to unsigned types.
- floating-to-integral conversion truncates toward zero; NaN/infinity cannot be converted to integral coefficients.
- floating-point narrowing checks representable range, but rounding and underflow may still remove information or normalize a leading coefficient to zero.
- time and result space: O(n).

## insertBefore() and insertAfter()

- insert a single coefficient or k copies at a specified index, returning a new normalized polynomial.
- insertBefore() accepts an index equal to the stored coefficient count to append; insertAfter() requires an existing coefficient index.
- invalid indices throw std::out_of_range; checked excessive coefficient counts throw std::length_error. allocation failures can still occur.
- appending only zero coefficients may disappear during normalization.
- time and result space: O(n+k), O(n) for a single insertion, including copying the original coefficients.

## shift()

- a positive offset inserts low-order zero coefficients, equivalent to multiplication by x^k.
- a negative offset discards low-order coefficients, equivalent to taking the ordinary polynomial quotient by x^k.
- zero offset returns a copy; a sufficiently negative offset returns zero. negative exponents are not represented.
- signed minimum offsets are handled without negating INT_MIN directly.
- zero input: O(1); zero/negative shift: O(n); positive shift by k: O(n+k) time and result space.

## differentiate()

- calculates the ordinary derivative; constants and zero return zero.
- preserves coefficient type T. multiplication by the exponent and conversion of large exponents to T may overflow, wrap, truncate or lose precision.
- time and result space: O(n).

## integral(constant) and antiDerivative(constant)

- compute an antiderivative with an optional constant of integration (default zero). antiDerivative() is an alias.
- integral coefficients remain T if all resulting coefficients are exactly representable by integer division; otherwise the entire result is promoted to Polynomial<double>.
- floating-point coefficients retain T. integer-to-double conversion, fractional arithmetic and floating-point underflow/rounding can lose precision.
- the caller must provide the desired integration constant for subsequent integrations; the library does not symbolically represent arbitrary constants.
- time and result space: O(n).

## integral(ll, ul)

- evaluates the antiderivative at the upper and lower limits and subtracts the results.
- for integral coefficients, returns a variant<T, double>; checked integer evaluation and subtraction promote on detected overflow or unsigned underflow.
- bounds use T; fractional bounds for an integral polynomial require explicit casting.
- promoting the antiderivative can keep the result in double even when the final mathematical answer is an integer.
- floating-point cancellation can affect nearly equal bounds. nonfinite inputs and mathematical range are not universally validated.
- time and auxiliary/result storage: O(n), including antiderivative construction.

## power()

- uses exponentiation by squaring for non-negative integer exponents; exponent zero returns the constant polynomial one, including 0^0.
- negative exponents throw std::invalid_argument; rational functions and Laurent polynomials are not represented.
- performs O(log k) polynomial multiplications for k > 1. total cost and memory depend on the degree growth and multiplication algorithm; this is not O(log k) scalar time.
- intermediate coefficient and allocation overflow remain possible.

## horner(), evaluate() and compose()

- the private templated horner() supports scalar substitution of type T and polynomial substitution of the same coefficient type.
- scalar evaluate() requires O(n) operations and O(1) auxiliary space.
- compose() uses O(n) polynomial multiplication/addition stages; intermediate and output degrees can grow substantially, and total time is not simply O(n).
- neither operation automatically promotes coefficient types; use cast<U>() before fractional evaluation or when greater precision is needed.
- arithmetic overflow, cancellation and intermediate allocation limits remain possible.

## monic()

- divides a nonzero polynomial by its leading coefficient; zero throws std::invalid_argument.
- uses the same exact-or-promoted return policy and numeric restrictions as divide().
- time and result space: O(n).

## gcd() and lcm()

- gcd() applies the iterative polynomial Euclidean algorithm and returns a monic result; gcd(0,0) is zero.
- lcm() returns zero if either operand is zero; otherwise uses gcd(), division, multiplication and monic normalization.
- integral intermediates can promote to double; subsequent calculations continue with the promoted coefficient type.
- floating-point remainder calculations and exact normalization can produce inaccurate or ill-conditioned GCDs; a numerical tolerance policy for approximate GCD is not implemented.
- ordinary long-division Euclid has O(nm) coefficient-operation complexity for nonconstant degrees n and m under exact arithmetic, with O(n+m) peak coefficient storage; one promotion can add a restart or promoted stage.
- lcm cost additionally depends on the division and multiplication sizes. intermediate multiplication can overflow even when the normalized result would fit the coefficient range.

## roots()

### supported behaviour

- returns std::vector<double> of approximate real roots in ascending order, counting estimated multiplicities.
- zero polynomial throws std::domain_error; a finite nonzero constant returns an empty vector.
- linear roots use direct division; quadratic roots use a power-of-two scaled discriminant and sign-aware Vieta reconstruction, with long double refinement.
- higher-degree roots first extract exact zero factors, calculate a conservative Cauchy range, recursively calculate real derivative roots, then partition into monotone intervals.
- sign-changing intervals use bisection. critical points with a sufficiently small scaled residual are treated as repeated roots; multiplicity is estimated from the derivative's multiplicity plus one.
- intermediate roots and critical points remain long double; only final results are converted to double.
- nonreal roots are omitted; complex roots are deferred.

### private root helpers

| helper | role | complexity |
|---|---|---|
| `isFinite()` | reject NaN and infinity by comparing numeric limits | O(1) |
| `padRootBound()` | epsilon-based conservative floating-point bound padding | O(1) |
| `cauchyRootBound()` | maximum absolute lower coefficient divided by leading magnitude, plus one | O(n) time, O(1) auxiliary space |
| `evaluateForRoots()` | direct or reciprocal scaled Horner; returns signed value and absolute-coefficient scale | O(n) time, O(1) auxiliary space |
| `bisectRoot()` | bracket sign-changing roots with cached evaluations and overflow-safe midpoints | O(nB) time, O(1) auxiliary space |
| `rootsLongDouble()` | recursive internal real-root solver | dependent on degree and bisection iterations |

B denotes the number of bisection iterations required for the current interval and floating-point precision. each evaluation performs O(n) work. bisection stops at a computed zero or when no further representable subdivision is possible.

### known limitations

- numerical real-root isolation is not an exact algebraic root or multiplicity proof; near-coincident roots can merge, be missed or be assigned incorrect multiplicity.
- extreme coefficient ratios can cause a required Cauchy bound to exceed double range even if some or all roots are representable. the padded bound intentionally rejects certain inputs near the range limit.
- selected nonfinite values and detected overflow/underflow cause exceptions; not every source of loss of significance can be detected.
- internal precision depends on the platform's long double representation; conversion to double imposes an additional range and precision limit.
- reciprocal Horner reduces overflow risk, but cancellation and subnormal underflow can still affect sign and residual estimates.
- ordinary floating-point evaluation and approximate derivative roots can be unreliable for ill-conditioned polynomials.
- deep derivative recursion and storage can become expensive at high degree; no more advanced isolation algorithm or exact Sturm sequence is provided.

### complexity

for degree d, each recursive level may require O(k) brackets of a degree-k polynomial, where each bracket performs at most B evaluations costing O(k). a conservative aggregate bound is O(B d^3 + d^2 log d) time for the dense derivative recursion (excluding fixed-format range-reduction details), with O(d^2) worst-case retained coefficient and boundary storage and O(d) recursion depth. the actual cost depends on the number and separation of roots.

## testing coverage

- implemented entries: 49/49 (38 public signatures and 11 private helpers).
- ordinary runtime checks: 579,420/579,420 passed.
- 14 standalone API type assertions compiled; not included separately in the runtime count.
- optional stress suite: 579,473/579,473 passed, comprising the ordinary suite plus 53 additional checks.
- all 11 repository ctest targets passed; latest algebra target runtime was 0.65 seconds and total ctest runtime was 1.17 seconds on the development build.
- deterministic randomized multiplication and division cases, promoted division, quotient/remainder identities, calculus, compound operators, coefficient manipulation, type casts, gcd/lcm, power and composition are covered.
- real-root tests cover known linear through degree-ten factorizations, repeated and zero roots, real/nonreal factor mixtures, randomized independent factorizations, sorted results, large and tiny coefficient scales, tiny roots, nonfinite inputs and range errors.
- the two previously reproduced floating-point stress regressions now pass: squaring [1e16, 1] and constant division [1.0] / [49.0].
- expanded sanitizer, cross-compiler and cross-platform verification remain pending.

## deferred features

- complex roots and complex coefficient types, after the complex submodule
- Laurent, sparse and multivariate polynomials
- factorization, interpolation, extended gcd, FFT/NTT and arbitrary-precision or exact rational arithmetic

## pending improvements

- [x] current dense real-polynomial scope and explicit return-type promotion policy
- [x] calculus, composition, coefficient manipulation and compound assignments
- [x] roots of arbitrary degree with numerical isolation and estimated multiplicity
- [x] ordinary runtime and optional floating-point stress tests
- [x] resolve the reproduced Karatsuba cancellation and non-dyadic division cases
- [ ] mixed coefficient-type and evaluation-type promotion
- [ ] more stable fast floating-point multiplication and benchmark-calibrated Karatsuba threshold
- [ ] strengthen general division accuracy, approximate gcd/lcm, root multiplicity and numerical error bounds
- [ ] check arithmetic and allocation-related overflow comprehensively
- [ ] standardize NaN, infinity and signed-zero handling
- [ ] additional stress, numerical boundary and sanitizer testing on the current repository
- [ ] cross-compiler and cross-platform testing
- [ ] deferred polynomial extensions

## navigation

[return to algebra limitations](README.md)

[return to limitations index](../README.md)