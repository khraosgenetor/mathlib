# power function limitations

## implementation status

| function | status |
|---|---|
| `power()` | implemented |
| `power_d()` | implemented |
| `square()` | implemented |
| `cube()` | implemented |
| `exponentSearch()` | implemented |
| `hdpe()` | implemented |
| `lpge()` | implemented |

implementation: 7/7 (100%)

the total includes the shared `exponentSearch()` helper and six user-facing power functions.

## general limitations

- arbitrary-precision exponentiation is not supported.
- complex-valued exponentiation is not supported.
- overflow and underflow are not comprehensively detected.
- floating-point calculations are subject to rounding and precision loss.
- numeric promotion is not yet integrated with the core type system.
- integral base types may be converted to double, resulting in precision loss.
- numerical accuracy depends on the input magnitude and underlying floating-point representation.
- the powers and exponential submodules depend on each other.

## power()

### supported behaviour

- computes a base raised to an integer exponent.
- supports positive, negative and zero exponents.
- returns one for a zero exponent.
- defines zero raised to zero as one.
- zero raised to a negative exponent throws `std::invalid_argument`.
- integral base types produce double results.
- floating-point base types retain their original type.
- uses binary exponentiation through repeated squaring.
- handles negative integer exponents without negating the exponent.
- preserves direct division for ordinary negative exponents and switches to reciprocal scaling when squaring would risk leaving the normal range.

### known limitations

- exponent type is restricted to int.
- fractional exponents are not supported.
- fractional arguments supplied as exponents may be implicitly truncated.
- out-of-range exponent conversions are not explicitly validated.
- integral bases may lose precision when converted to double.
- floating-point rounding errors may accumulate.
- the reciprocal-scaling fallback addresses premature overflow and loss of precision from subnormal squared denominators; rounding at representation boundaries is still possible.
- final floating-point overflow and underflow are not comprehensively detected.
- NaN and infinity are not explicitly rejected.
- boolean bases and exponents are rejected at compile time.
- exact integer results are not guaranteed even when the mathematical result is integral.

### complexity

- time: O(1 + log(1 + |n|)).
- auxiliary space: O(1).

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

- inherits numerical and computational limitations from `exp()`, `ln()` and `power()`.
- complex-valued results are not supported.
- negative bases with fractional exponents are rejected even when a real-valued result exists mathematically.
- negative-base exponentiation requires an integer exponent strictly between the minimum and maximum representable int values.
- conversion to the common floating-point type may alter the exponent before integer validation.
- sufficiently large integer exponents may lose parity information after floating-point conversion.
- mixed numeric types may lose precision during promotion.
- positive-base exponentiation depends on the numerical accuracy of the logarithmic and exponential implementations.
- positive bases now use exp(b * ln(a)) for both signs of b, avoiding the overflowing or underflowing reciprocal denominator.
- very large logarithmic products are checked before multiplication; final overflow and underflow remain possible.
- large logarithmic arguments may cause numerical instability or exceed the supported exponential range.
- overflow and underflow of intermediate calculations are not comprehensively detected.
- results near mathematical domain boundaries require additional verification.

### complexity

for positive bases:

- time: O(1 + p + q + log²(1 + |k₁|) + log(1 + |k₂|)).
- auxiliary space: O(1).

where:

- p represents the number of logarithmic series terms evaluated.
- q represents the number of exponential series terms evaluated.
- k₁ represents the logarithmic range-reduction exponent.
- k₂ represents the exponential range-reduction exponent.

for supported negative bases:

- time: O(1 + log(1 + |n|)).
- auxiliary space: O(1).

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

- time: O(1).
- auxiliary space: O(1).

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

- time: O(1).
- auxiliary space: O(1).

## exponentSearch()

### supported behaviour

- finds the greatest integer k satisfying base^k <= compareValue.
- supports finite bases greater than one and positive finite target values.
- supports positive, negative and zero resulting exponents.
- returns the exponent, the corresponding calculated power and an exact-match flag.
- uses exponential search followed by binary refinement.
- evaluates candidate powers using `power()`.
- evaluates negative exponents directly to preserve consistency with `power()`.
- uses reciprocal-base evaluation as a fallback if direct negative-exponent evaluation returns zero.
- throws `std::invalid_argument` for inputs outside the supported domain.
- guards against signed overflow when doubling the search step and throws `std::overflow_error` when the search range is exceeded.

### known limitations

- bases less than or equal to one are not supported.
- zero, negative and non-finite target values are not supported.
- exponent range is restricted by the int type and conservative search bounds.
- calculated powers are subject to floating-point rounding.
- exact-match detection uses floating-point equality rather than exact real arithmetic.
- rounding errors may affect exponent selection near exact powers.
- the reciprocal-base fallback may produce different rounding behaviour from direct power evaluation.
- overflow and underflow of candidate powers are not comprehensively detected.
- a calculated power below the representable positive range may be returned as zero.
- previously calculated powers are not fully reused during successive searches.
- arbitrary-precision exponent search is not supported.
- inherits relevant numerical limitations from `power()`.

### complexity

- time: O(1 + log²(1 + |k|)).
- auxiliary space: O(1).

k represents the resulting exponent. both search phases require logarithmically many candidate evaluations, and each candidate evaluation uses binary exponentiation.

## hdpe()

### supported behaviour

- returns the greatest integer exponent k satisfying base^k <= compareValue.
- delegates the search to `exponentSearch()`.
- supports positive, negative and zero resulting exponents.
- returns an int regardless of the input arithmetic types.

### known limitations

- inherits the domain restrictions, exponent bounds and numerical limitations of `exponentSearch()`.
- returns the exponent rather than the corresponding power.
- floating-point rounding may affect the selected exponent near exact powers.

### complexity

- time: O(1 + log²(1 + |k|)).
- auxiliary space: O(1).

## lpge()

### supported behaviour

- returns the smallest integer exponent k satisfying base^k >= compareValue.
- delegates the search to `exponentSearch()`.
- returns the floor exponent when an exact match is detected.
- otherwise returns the floor exponent plus one.
- supports positive, negative and zero resulting exponents.
- returns an int regardless of the input arithmetic types.
- does not perform an additional exponentiation to check equality.

### known limitations

- inherits the domain restrictions, exponent bounds and numerical limitations of `exponentSearch()`.
- returns the exponent rather than the corresponding power.
- floating-point rounding may affect exact-match detection and the selected exponent.

### complexity

- time: O(1 + log²(1 + |k|)).
- auxiliary space: O(1).

## testing coverage

| function or category | passing tests |
|---|---:|
| `power()` | 26 |
| `power_d()` | 47 |
| `square()` | 14 |
| `cube()` | 14 |
| mathematical identities | 4 |
| `exponentSearch()` | 32 |
| `hdpe()` | 23 |
| `lpge()` | 23 |
| **total** | **183** |

all 183 tests have passed on the current development environment.

verification of exponent search includes exact and non-exact powers, negative exponents, fractional bases, numerical boundaries, invalid inputs, return types and binary exponent identities. dedicated regression checks cover consistency with negative decimal powers. 16 additional tests cover signed exponent limits, near-boundary reciprocal powers, subnormal results and very large finite real exponents.

## pending improvements

- [ ] integrate core numeric promotion
- [x] enforce numeric input restrictions for bases and real exponents
- [ ] enforce integral exponent restrictions in `power()`
- [x] implement exponentiation by squaring
- [x] avoid negating the minimum signed exponent and guard search-step overflow
- [x] implement exponent search for positive and negative exponents
- [x] implement floor and ceiling exponent wrappers
- [x] add dedicated exponent-search tests
- [x] correct the identified negative decimal power consistency issue
- [ ] optimize exponent search by storing and reusing calculated powers
- [ ] implement overflow and underflow detection
- [ ] improve large integer precision preservation
- [ ] improve exponent parity preservation
- [x] improve negative-exponent numerical stability using guarded reciprocal scaling and signed logarithmic products
- [ ] standardize NaN, infinity and signed-zero handling
- [ ] expand mathematical domain boundary testing
- [ ] expand floating-point accuracy testing
- [x] verify standalone powers/exponential header compilation on GCC
- [x] run the arithmetic suite with undefined-behaviour and float-cast-overflow sanitizers on GCC
- [ ] perform additional sanitizer testing
- [ ] perform cross-platform testing
- [ ] benchmark computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)
