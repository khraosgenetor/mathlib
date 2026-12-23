# power function limitations

## implementation status

| function | status |
|---|---|
| `power()` | implemented |
| `power_d()` | implemented |
| `square()` | implemented |
| `cube()` | implemented |

implementation: 4/4 (100%)

## general limitations

- arbitrary-precision exponentiation is not supported.
- complex-valued exponentiation is not supported.
- overflow and underflow are not comprehensively detected.
- floating-point calculations are subject to rounding and precision loss.
- numeric promotion is not yet integrated with the core type system.
- integral base types may be converted to double, resulting in precision loss.
- numerical accuracy depends on the input magnitude and underlying floating-point representation.

## power()

### supported behaviour

- computes a base raised to an integer exponent.
- supports positive, negative, and zero exponents.
- returns one for a zero exponent.
- defines zero raised to zero as one.
- zero raised to a negative exponent throws `std::domain_error`.
- integral base types produce double results.
- floating-point base types retain their original type.

### known limitations

- exponent type is restricted to int.
- fractional exponents are not supported.
- fractional arguments supplied as exponents may be implicitly truncated.
- out-of-range exponent conversions are not explicitly validated.
- exponentiation is performed through repeated multiplication or division.
- exponentiation by squaring is not implemented.
- large exponent magnitudes may require significant computation time.
- exponent values equal to the minimum or maximum representable int may cause loop-counter overflow.
- integral bases may lose precision when converted to double.
- repeated multiplication or division may accumulate floating-point rounding errors.
- floating-point overflow and underflow are not detected.
- NaN and infinity are not explicitly rejected.
- boolean bases and exponents are rejected at compile time.
- exact integer results are not guaranteed even when the mathematical result is integral.

### complexity

- time: O(|n|)
- auxiliary space: O(1)

n represents the integer exponent.

## power_d()

### supported behaviour

- computes exponentiation using real-valued bases and exponents.
- supports positive bases with real exponents.
- supports negative bases when the exponent is an integer within the supported range.
- returns one for a zero exponent after input validation.
- defines zero raised to zero as one.
- returns zero for zero raised to a positive exponent.
- rejects zero raised to a negative exponent.
- rejects negative bases with non-integral exponents.
- rejects non-finite inputs.
- uses `exp()` and `ln()` for positive-base real exponentiation.
- delegates supported negative-base exponentiation to `power()`.

### known limitations

- inherits numerical and computational limitations from `exp()`, `ln()`, and `power()`.
- complex-valued results are not supported.
- negative bases with fractional exponents are rejected even when a real-valued result exists mathematically.
- negative-base exponentiation requires an integer exponent strictly between the minimum and maximum representable int values.
- integer exponents outside this supported range are rejected for negative bases.
- conversion to the common floating-point type may alter the exponent before integer validation.
- sufficiently large integer exponents may lose parity information after floating-point conversion.
- mixed numeric types may lose precision during promotion.
- positive-base exponentiation depends on the numerical accuracy of the logarithmic and exponential implementations.
- negative exponents for positive bases are evaluated using reciprocal exponentiation.
- intermediate exponentiation may overflow even when the final reciprocal is representable.
- intermediate exponentiation may underflow and affect reciprocal computation.
- large positive or negative logarithmic arguments may cause numerical instability.
- exponential cancellation may significantly reduce accuracy for certain input combinations.
- overflow and underflow of intermediate calculations are not comprehensively detected.
- convergence failures from dependent functions may propagate to the caller.
- results near mathematical domain boundaries require additional verification.

### complexity

for positive bases:

- time: O(p³ + q³ + k)
- auxiliary space: O(1)

where:

- p represents the number of logarithmic series terms evaluated.
- q represents the number of exponential series terms evaluated.
- k represents the number of logarithmic range-reduction operations.

for supported negative bases:

- time: O(|n|)
- auxiliary space: O(1)

n represents the integer exponent.

## square()

### supported behaviour

- computes the square of a numeric input.
- delegates computation to `power()` with an exponent of two.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `power()`.
- integral inputs may lose precision during conversion to double.
- sufficiently large inputs may produce floating-point overflow.
- sufficiently small non-zero inputs may produce floating-point underflow.
- exact integer squares are not guaranteed for large integral inputs.
- NaN and infinity are not explicitly rejected.
- boolean inputs are rejected at compile time.

### complexity

- time: O(1)
- auxiliary space: O(1)

## cube()

### supported behaviour

- computes the cube of a numeric input.
- delegates computation to `power()` with an exponent of three.
- preserves the mathematical sign of ordinary finite non-zero inputs when the result is representable.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `power()`.
- integral inputs may lose precision during conversion to double.
- sufficiently large inputs may produce floating-point overflow.
- sufficiently small non-zero inputs may produce floating-point underflow.
- exact integer cubes are not guaranteed for large integral inputs.
- NaN and infinity are not explicitly rejected.
- boolean inputs are rejected at compile time.

### complexity

- time: O(1)
- auxiliary space: O(1)

## testing coverage

| function or category | passing tests |
|---|---:|
| `power()` | 17 |
| `power_d()` | 40 |
| `square()` | 14 |
| `cube()` | 14 |
| mathematical identities | 4 |
| total | 89 |

all 89 tests have passed on the current development environment.

## pending improvements

- [ ] integrate core numeric promotion
- [x] enforce numeric input restrictions for bases and real exponents
- [ ] enforce integral exponent restrictions in `power()`
- [ ] implement exponentiation by squaring
- [ ] prevent exponent loop-counter overflow
- [ ] implement overflow and underflow detection
- [ ] improve large integer precision preservation
- [ ] improve exponent parity preservation
- [ ] improve negative-exponent numerical stability
- [ ] standardize NaN, infinity, and signed-zero handling
- [ ] expand mathematical domain boundary testing
- [ ] expand floating-point accuracy testing
- [ ] verify standalone header compilation
- [ ] perform sanitizer testing
- [ ] perform cross-platform testing
- [ ] benchmark computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)