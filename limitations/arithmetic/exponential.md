# exponential and logarithmic function limitations

## implementation status

| function | status |
|---|---|
| `ln()` | implemented |
| `log()` | implemented |
| `log2()` | implemented |
| `log10()` | implemented |
| `exp()` | implemented |
| `exp2()` | implemented |
| `exp10()` | implemented |

implementation: 7/7 (100%)

## general limitations

- calculations are restricted to real-valued mathematical domains.
- arbitrary-precision arithmetic is not supported.
- complex logarithms and exponential functions are not supported.
- numerical accuracy depends on the underlying floating-point type.
- integral inputs may lose precision during conversion to double.
- numeric promotion is not yet integrated with the core type system.
- series convergence does not necessarily guarantee numerical correctness.
- overflow and underflow are not comprehensively detected.
- handling of non-finite inputs is not standardized.
- rigorous approximation error bounds are not implemented.
- numerical accuracy across the entire representable input range has not been verified.

## ln()

### supported behaviour

- computes the natural logarithm of a positive real number.
- returns zero for an input of one.
- rejects zero and negative inputs with `std::domain_error`.
- rejects NaN and positive infinity with `std::invalid_argument` through `exponentSearch()`.
- integral inputs produce double results.
- floating-point inputs retain their original type.
- uses binary range reduction through `exponentSearch()`.
- reduces the input to r satisfying 1 <= r < 2 under normal numerical conditions.
- returns early for exact powers of two.
- evaluates the arctanh Maclaurin series after substituting y = (r - 1) / (r + 1).
- evaluates successive series terms using a recurrence relation.
- reconstructs the result using k * ln(2) + ln(r).
- uses a relative convergence tolerance derived from machine epsilon.
- avoids repeated power and partial sum calculations.

### known limitations

- logarithms of non-positive real numbers are not supported.
- the stored ln(2) constant has finite precision.
- range reduction and reconstruction may introduce rounding errors.
- inputs extremely close to one from below may experience cancellation error.
- the convergence criterion is not a rigorous bound on total approximation error.
- convergence is determined by comparing the next term against the relative tolerance.
- no explicit maximum iteration count is enforced.
- non-finite intermediate values are not explicitly checked.
- extreme positive inputs and subnormal values have not been exhaustively verified.
- inherits relevant numerical limitations from `exponentSearch()`, `power()` and `abs()`.

### complexity

- time: O(1 + n + log²(1 + |k|)).
- auxiliary space: O(1).

where n represents the number of series terms evaluated and k represents the binary range-reduction exponent.

for fixed floating-point precision, the range reduction bounds the required number of series terms, giving O(1 + log²(1 + |k|)) time.

## log()

### supported behaviour

- computes the logarithm of a positive real number with a specified positive base.
- supports bases greater than zero, excluding one.
- rejects non-positive arguments and invalid bases.
- evaluates the result using the change-of-base identity.
- delegates natural logarithm calculations to `ln()`.
- integral common types produce double results.

### known limitations

- inherits relevant limitations from `ln()`.
- mixed numeric types follow standard c++ common-type rules.
- integer-to-floating-point conversion may lose precision.
- bases sufficiently close to one may produce numerical instability.
- division by a very small natural logarithm may amplify approximation errors.
- conversion of a base to the common floating-point type may round it to one.
- domain validation performed before conversion does not guarantee that the converted base remains valid.
- floating-point overflow and underflow in the final quotient are not comprehensively detected.
- non-finite inputs are handled indirectly through dependent logarithm evaluations.
- two separate natural logarithm evaluations are required.

### complexity

- time: O(1 + p + q + log²(1 + |k₁|) + log²(1 + |k₂|))
- auxiliary space: O(1)

where:

- p and q represent the series terms evaluated for the argument and base.
- k₁ and k₂ represent their respective binary range-reduction exponents.

## log2()

### supported behaviour

- computes the base-two logarithm.
- delegates computation to `log()` with a base of two.
- supports positive real inputs.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `log()` and `ln()`.
- does not use a specialized binary logarithm algorithm.
- exact results for integer powers of two are not guaranteed.
- calls ln(2) rather than directly using the stored ln(2) constant; ln() uses its exact-power early return.
- floating-point division introduces additional rounding errors.
- extreme positive inputs require further numerical verification.

### complexity

- time: O(1 + n + log²(1 + |k|)), treating the fixed-base logarithm evaluation as constant.
- auxiliary space: O(1)

## log10()

### supported behaviour

- computes the base-ten logarithm.
- delegates computation to `log()` with a base of ten.
- supports positive real inputs.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `log()` and `ln()`.
- does not use a specialized decimal logarithm algorithm.
- exact results for integer powers of ten are not guaranteed.
- the natural logarithm of the base is recomputed during each call.
- floating-point division introduces additional rounding errors.
- extreme positive inputs require further numerical verification.

### complexity

- time: O(1 + n + log²(1 + |k|)), treating the fixed-base logarithm evaluation as constant.
- auxiliary space: O(1)

## exp()

### supported behaviour

- computes the natural exponential function.
- supports ordinary positive, negative and zero real inputs.
- returns one for zero.
- integral inputs produce double results.
- floating-point inputs retain their original type.
- performs binary range reduction using the stored ln(2) constant.
- calculates the range-reduction exponent using `round()`.
- reduces the input to approximately [-ln(2)/2, ln(2)/2].
- evaluates the exponential Maclaurin series using a term recurrence.
- reconstructs the result using binary exponentiation.
- uses a relative convergence tolerance derived from machine epsilon.
- avoids repeated power, factorial and partial sum calculations during series evaluation.

### known limitations

- large positive inputs may cause intermediate or final overflow.
- large negative inputs may cause intermediate or final underflow.
- the range-reduction exponent must be representable as int.
- conversion of the range-reduction exponent to int is not comprehensively validated.
- the intermediate value 2^k may overflow or underflow even when the final result would be representable.
- scaling through an integral base literal may use double precision instead of the intended floating-point return type.
- NaN and infinity are not explicitly rejected before range reduction.
- non-finite intermediate values may cause incorrect convergence detection.
- the convergence criterion is not a rigorous approximation error bound.
- no explicit maximum series iteration count is enforced.
- range reduction reduces cancellation for negative arguments but does not eliminate rounding error.
- inherits relevant numerical limitations from `power()`, `round()` and `abs()`.

### complexity

- time: O(1 + n + log(1 + |k|)).
- auxiliary space: O(1).

where n represents the number of series terms evaluated and k represents the binary range-reduction exponent.

for fixed floating-point precision, the range reduction bounds the required number of series terms, giving O(1 + log(1 + |k|)) time.

## exp2()

### supported behaviour

- computes two raised to a real exponent.
- evaluates the natural exponential of the input multiplied by ln(2).
- delegates computation to `exp()` and `ln()`.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `exp()` and `ln()`.
- does not use a specialized binary exponential algorithm.
- exact results for integral exponents are not guaranteed.
- calls ln(2) rather than directly using the stored ln(2) constant.
- multiplication by ln(2) introduces rounding errors.
- rounding and intermediate scaling errors may affect negative exponents.
- intermediate and final overflow or underflow are not comprehensively detected.
- non-finite input handling is inherited from dependent functions.

### complexity

- time: O(1 + n + log(1 + |k|)), treating the fixed logarithm evaluation as constant.
- auxiliary space: O(1)

## exp10()

### supported behaviour

- computes ten raised to a real exponent.
- evaluates the natural exponential of the input multiplied by ln(10).
- delegates computation to `exp()` and `ln()`.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `exp()` and `ln()`.
- does not use a specialized decimal exponential algorithm.
- exact results for integral exponents are not guaranteed.
- ln(10) is evaluated during each call.
- multiplication by ln(10) introduces rounding errors.
- rounding and intermediate scaling errors may affect negative exponents.
- intermediate and final overflow or underflow are not comprehensively detected.
- non-finite input handling is inherited from dependent functions.

### complexity

- time: O(1 + n + log(1 + |k|)), treating the fixed logarithm evaluation as constant.
- auxiliary space: O(1)

## testing coverage

| function or category | passing tests |
|---|---:|
| `ln()` | 25 |
| `log()` | 24 |
| `log2()` | 18 |
| `log10()` | 18 |
| `exp()` | 10 |
| `exp2()` | 13 |
| `exp10()` | 13 |
| inverse function identities | 2 |
| total | 123 |

all 123 tests have passed on the current development environment.

### testing limitations

- passing tests do not establish numerical correctness across the entire supported domain.
- combined absolute and relative error tolerances may conceal substantial relative errors for results close to zero.
- extreme negative exponential arguments require additional verification.
- subnormal inputs and outputs have not been exhaustively tested.
- non-finite intermediate behaviour and convergence safeguards require additional testing.
- exact-power detection and range-reduction boundaries require additional testing.
- maximum approximation errors have not been comprehensively measured.

## pending improvements

- [ ] integrate core numeric promotion
- [x] enforce numeric input restrictions (including exclusion of bool)
- [x] implement logarithmic range reduction
- [x] implement exponential range reduction
- [x] implement exact-power early returns for logarithms
- [x] replace the ordinary logarithmic series with the arctanh series
- [x] reduce cancellation for negative exponential arguments through range reduction
- [x] eliminate unnecessary partial sum recomputation
- [x] implement incremental series term calculation
- [ ] improve convergence detection
- [ ] enforce a maximum iteration count
- [ ] validate the range-reduction exponent before conversion to int
- [ ] optimize exponent search through reuse of calculated powers
- [ ] implement rigorous approximation error bounds
- [ ] detect non-finite intermediate results
- [ ] implement overflow and underflow detection
- [ ] improve logarithm accuracy near one
- [ ] improve logarithm accuracy for bases near one
- [ ] evaluate specialized binary and decimal algorithms
- [ ] evaluate reusable logarithmic constants
- [ ] expand extreme input testing
- [ ] expand relative error testing near zero
- [ ] verify standalone header compilation
- [ ] verify circular header dependency handling
- [ ] perform sanitizer testing
- [ ] perform cross-platform testing
- [ ] benchmark numerical accuracy and computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)
