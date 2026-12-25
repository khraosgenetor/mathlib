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
- centers the reduced argument in [1/sqrt(2), sqrt(2)) under normal numerical conditions.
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
- symmetric range reduction avoids the observed cancellation near one; rounding errors are still possible.
- the convergence criterion is not a rigorous bound on total approximation error.
- convergence is determined by comparing the next term against the relative tolerance.
- the series is capped at 1000 iterations; failure to converge or non-finite series intermediates throw `std::runtime_error`.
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
- divides `ln(a)` by the stored ln(2) constant.
- supports positive real inputs.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `ln()`.
- does not use a specialized binary logarithm algorithm.
- exact results for integer powers of two are not guaranteed.
- floating-point division introduces additional rounding errors.
- extreme positive inputs require further numerical verification.

### complexity

- time: O(1 + n + log²(1 + |k|)).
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
- reconstructs the result using binary exponentiation in the return type, splitting scaling near the range boundaries.
- rejects non-finite exponents with `std::domain_error`.
- uses conservative binary floating-point bounds for clear overflow and underflow before converting the range-reduction exponent to int.
- checks the range-reduction exponent before rounding and conversion.
- enforces a 1000-iteration limit and checks for non-finite series intermediates.
- uses a relative convergence tolerance derived from machine epsilon.
- avoids repeated power, factorial and partial sum calculations during series evaluation.

### known limitations

- final overflow and underflow can still occur; on the tested binary floating-point formats the results may be infinity or zero.
- the range-reduction exponent must fit in int after the range checks; unsupported values throw `std::overflow_error`.
- split scaling avoids the observed premature overflow and underflow, but correct rounding at every boundary is not guaranteed.
- non-finite series intermediates or failure to converge within 1000 iterations throw `std::runtime_error`.
- the convergence criterion is not a rigorous approximation error bound.
- range reduction reduces cancellation but does not eliminate rounding error.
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
- delegates computation to `exp()` using the stored ln(2) constant.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `exp()`.
- does not use a specialized binary exponential algorithm.
- exact results for integral exponents are not guaranteed.
- multiplication by ln(2) introduces rounding errors.
- rounding and intermediate scaling errors may affect negative exponents.
- intermediate and final overflow or underflow are not comprehensively detected.
- non-finite input handling is inherited from dependent functions.

### complexity

- time: O(1 + n + log(1 + |k|)).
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
- very large finite inputs are checked before multiplication by ln(10) to avoid intermediate overflow.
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
| `ln()` | 32 |
| `log()` | 24 |
| `log2()` | 18 |
| `log10()` | 18 |
| `exp()` | 22 |
| `exp2()` | 15 |
| `exp10()` | 16 |
| inverse function identities | 2 |
| total | 147 |

all 147 tests have passed on the current development environment.

### testing limitations

- passing tests do not establish numerical correctness across the entire supported domain.
- ordinary tests use combined absolute and relative tolerances; new boundary regression tests use strict relative comparisons or exact subnormal comparisons.
- 24 additional checks cover cancellation near one, symmetric reduction boundaries, scaling limits, subnormal results and non-finite exponential inputs.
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
- [x] enforce a maximum iteration count
- [x] validate the range-reduction exponent before conversion to int
- [ ] optimize exponent search through reuse of calculated powers
- [ ] implement rigorous approximation error bounds
- [x] detect non-finite series intermediates
- [ ] implement overflow and underflow detection
- [x] improve logarithm accuracy near one using symmetric range reduction
- [x] split exponential scaling near representable range boundaries
- [ ] improve logarithm accuracy for bases near one
- [ ] evaluate specialized binary and decimal algorithms
- [ ] evaluate reusable logarithmic constants
- [x] add selected extreme input regression tests
- [ ] expand exhaustive extreme input testing
- [x] add strict relative-error regression tests near zero
- [ ] expand systematic relative-error testing near zero
- [x] verify standalone powers/exponential header compilation on GCC
- [x] run the arithmetic suite with undefined-behaviour and float-cast-overflow sanitizers on GCC
- [ ] perform additional sanitizer testing
- [ ] perform cross-platform testing
- [ ] benchmark numerical accuracy and computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)
