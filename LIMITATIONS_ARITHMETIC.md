# arithmetic limitations

this document tracks the known limitations, numerical accuracy concerns, implementation constraints, and testing status of the arithmetic module.

passing the current test suite does not guarantee correctness across all representable inputs.

## implementation and testing status

| submodule | implemented | passed | failed |
|---|---:|---:|---:|
| basic | 12/12 | 68 | 0 |
| integer | 2/7 | 11 | 0 |
| powers | 4/4 | 89 | 0 |
| exponential | 7/7 | 123 | 0 |
| roots | 3/3 | 82 | 0 |
| rounding | 0/4 | — | — |
| comparison | 0/3 | — | — |
| total | 28/40 | 373 | 0 |

- [x] initial arithmetic testing
- [x] template return type testing
- [x] domain validation testing
- [x] mathematical identity testing
- [ ] comprehensive boundary testing
- [ ] sanitizer testing
- [ ] standalone header testing
- [ ] numerical stability verification
- [ ] performance benchmarking
- [ ] comprehensive overflow and underflow handling

## basic

### add(), subtract(), mul()

**known limitations**

- [ ] signed integer overflow is not detected.
- [ ] unsigned integer wraparound is not detected.
- [ ] mixed signed and unsigned operands may produce unexpected results.
- [ ] floating-point overflow and underflow are not detected.
- [ ] non-finite inputs are not explicitly handled.
- [ ] mixed arithmetic types may introduce precision loss.
- [ ] arithmetic input constraints are not explicitly enforced.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### diff()

**known limitations**

- [ ] inherits the limitations of subtract() and abs().
- [ ] subtraction may overflow before absolute value is calculated.
- [ ] unsigned subtraction may wrap around.
- [ ] differences involving NaN may incorrectly return zero.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### div()

**supported behaviour**

- division involving integral and floating-point operands.
- exact integral division returns the integral alternative.
- fractional integral division returns the double alternative.
- division by zero throws std::invalid_argument.

**known limitations**

- [ ] minimum signed integer divided by -1 may cause undefined behaviour.
- [ ] fractional results involving large integers may lose precision.
- [ ] variant-based return types require additional handling by callers.
- [ ] mixed signed and unsigned operands may produce unexpected results.
- [ ] inherits applicable limitations of mod().
- [ ] non-finite inputs are not explicitly handled.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### mod()

**supported behaviour**

- integral remainder calculation.
- floating-point remainder calculation.
- modulo by zero throws std::invalid_argument.

**known limitations**

- [ ] floating-point quotient conversion to long long may exceed its representable range.
- [ ] conversion of NaN or infinity to long long may cause undefined behaviour.
- [ ] minimum signed integer divided by -1 may cause undefined behaviour.
- [ ] floating-point cancellation may reduce remainder accuracy.
- [ ] negative operands follow truncation-based remainder semantics rather than Euclidean modulo semantics.
- [ ] mixed signed and unsigned operands may produce unexpected results.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### reciprocal()

**known limitations**

- [ ] inherits the limitations of div().
- [ ] integral inputs produce variant-based return types.
- [ ] very small floating-point inputs may produce overflow.
- [ ] very large floating-point inputs may produce underflow.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### abs()

**known limitations**

- [ ] absolute value of the minimum signed integer may cause signed overflow.
- [ ] NaN incorrectly produces zero.
- [ ] signed zero is not preserved.
- [ ] non-arithmetic input types are not explicitly rejected.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### sgn()

**known limitations**

- [ ] NaN incorrectly produces zero.
- [ ] positive and negative zero are not distinguished.
- [ ] non-arithmetic input types are not explicitly rejected.

**complexity**

- time: O(1)
- auxiliary space: O(1)

### negate()

**known limitations**

- [ ] negation of the minimum signed integer may cause signed overflow.
- [ ] unsigned inputs may wrap around instead of producing negative results.
- [ ] inherits applicable limitations of mul().

**complexity**

- time: O(1)
- auxiliary space: O(1)

### sigma()

**supported behaviour**

- inclusive integer intervals.
- positive, negative, and zero indices.
- empty sums return zero.
- single-element intervals.
- callable-based return type deduction.
- capturing lambda expressions.

**known limitations**

- [ ] accumulator overflow and underflow are not detected.
- [ ] an upper limit equal to INT_MAX may cause iteration counter overflow.
- [ ] floating-point rounding errors accumulate during summation.
- [ ] compensated summation is not implemented.
- [ ] callable return types are not explicitly constrained.
- [ ] wider integer index types are not supported.
- [ ] large intervals may require significant execution time.

**complexity**

- time: O(n)
- auxiliary space: O(1)

where n is the number of evaluated terms, assuming constant-time callable evaluation.

### pi()

**supported behaviour**

- inclusive integer intervals.
- positive, negative, and zero indices.
- empty products return one.
- single-element intervals.
- callable-based return type deduction.
- capturing lambda expressions and function pointers.
- callable exception propagation.

**known limitations**

- [ ] accumulator overflow and underflow are not detected.
- [ ] an upper limit equal to INT_MAX may cause iteration counter overflow.
- [ ] floating-point rounding errors accumulate during multiplication.
- [ ] intermediate products may overflow even when the final mathematical result is representable.
- [ ] callable return types are not explicitly constrained.
- [ ] wider integer index types are not supported.
- [ ] large intervals may require significant execution time.

**complexity**

- time: O(n)
- auxiliary space: O(1)

where n is the number of evaluated terms, assuming constant-time callable evaluation.

## integer

### factorial()

**supported behaviour**

- non-negative integer arguments.
- 0! = 1.
- negative argument validation.
- overflow detection.
- exact results within the representable range.

**known limitations**

- [ ] limited by the maximum value of unsigned long long.
- [ ] on platforms with 64-bit unsigned long long, values beyond 20! cannot be represented.
- [ ] non-integral arguments may be implicitly converted to int.
- [ ] arbitrary-precision integer arithmetic is not implemented.
- [ ] non-integer and complex factorials are not supported.

**complexity**

- time: O(n)
- auxiliary space: O(1)

### factorial_d()

**supported behaviour**

- non-negative integer arguments.
- 0! = 1.
- negative argument validation.
- overflow detection.
- extended factorial range using long double.

**known limitations**

- [ ] large factorials lose integer precision.
- [ ] maximum supported factorial depends on the platform's long double representation.
- [ ] non-integral arguments may be implicitly converted to int.
- [ ] arbitrary-precision arithmetic is not implemented.
- [ ] non-integer and complex factorials are not supported.

**complexity**

- time: O(n)
- auxiliary space: O(1)

### pending implementations

- [ ] gcd()
- [ ] lcm()
- [ ] is_prime()
- [ ] is_even()
- [ ] is_odd()

## powers

### power()

**supported behaviour**

- positive, negative, and zero integer exponents.
- positive, negative, and zero real bases.
- integral bases return double.
- floating-point base types are preserved.
- 0^0 is defined as 1.
- zero raised to a negative exponent throws std::domain_error.

**known limitations**

- [ ] repeated multiplication and division are inefficient for large exponents.
- [ ] exponentiation by squaring is not implemented.
- [ ] INT_MIN and INT_MAX exponents may cause iteration counter overflow.
- [ ] arithmetic overflow and underflow are not detected.
- [ ] floating-point rounding errors accumulate.
- [ ] non-finite bases are not explicitly handled.
- [ ] non-integral exponents may be implicitly converted to int.
- [ ] integral bases may lose precision when converted to double.

**complexity**

- time: O(|b|)
- auxiliary space: O(1)

where b is the integer exponent.

### power_d()

**supported behaviour**

- real exponents for positive real bases.
- integer exponents for negative real bases within the supported integer range.
- positive, negative, and zero exponents.
- non-finite input validation.
- domain validation.
- template-based common return type deduction.
- computation using exp() and ln().

**known limitations**

- [ ] negative bases with fractional exponents are rejected, including mathematically valid odd-denominator rational powers.
- [ ] complex-valued results are not supported.
- [ ] negative bases require integer exponents strictly between INT_MIN and INT_MAX.
- [ ] mixed-type conversion may change exponent precision or parity.
- [ ] large integral bases may lose precision.
- [ ] inherits numerical limitations of exp(), ln(), and power().
- [ ] intermediate exponent multiplication may overflow.
- [ ] reciprocal exponentiation may overflow or underflow at intermediate stages.
- [ ] final result overflow and underflow are not explicitly detected.
- [ ] non-finite input validation may be unreliable under fast-math optimizations.

**complexity**

- positive base: O(p³ + q³ + k)
- negative base: O(|b|)
- auxiliary space: O(1)

where p and q are exponential and logarithmic series iteration counts, k is the logarithmic range-reduction count, and b is the integer exponent.

### square(), cube()

**supported behaviour**

- positive, negative, and zero real inputs.
- template-based return type deduction.
- computation delegated to power().

**known limitations**

- [ ] inherit applicable limitations of power().
- [ ] arithmetic overflow and underflow are not detected.
- [ ] large integral inputs may lose precision when converted to double.
- [ ] non-finite inputs are not explicitly validated.

**complexity**

- time: O(1)
- auxiliary space: O(1)

## exponential

### exp()

**supported behaviour**

- positive, negative, and zero real arguments within the supported numerical range.
- Maclaurin series implementation.
- dynamic convergence tolerance based on machine epsilon.
- maximum iteration limit.
- convergence failure exception.
- template-based return type deduction.
- no dependency on standard library exponential functions.

**known limitations**

- [ ] partial sums are recalculated during every iteration.
- [ ] powers and factorials are repeatedly recalculated.
- [ ] term recurrence optimization is not implemented.
- [ ] exponential range reduction is not implemented.
- [ ] negative arguments may suffer catastrophic cancellation.
- [ ] intermediate powers may overflow before division by factorial.
- [ ] factorial calculations may overflow independently of the final result.
- [ ] overflow and underflow of the final result are not explicitly detected.
- [ ] non-finite inputs are not explicitly validated.
- [ ] NaN handling in abs() may cause false convergence.
- [ ] consecutive partial-sum convergence does not guarantee actual result accuracy.
- [ ] the maximum iteration count may be insufficient for some arguments.
- [ ] numerical accuracy across the complete floating-point range is not verified.

**complexity**

- time: O(n³)
- auxiliary space: O(1)

where n is the number of series iterations.

### ln()

**supported behaviour**

- positive real arguments.
- ln(1) = 0.
- non-positive and non-finite input validation.
- logarithmic range reduction using powers of two.
- reduced argument interval between 0.75 and 1.5.
- Maclaurin series implementation.
- dynamic convergence tolerance.
- maximum iteration limit.
- convergence failure exception.

**known limitations**

- [ ] partial sums are recalculated during every iteration.
- [ ] powers are repeatedly recalculated.
- [ ] term recurrence optimization is not implemented.
- [ ] range reduction uses repeated multiplication and division.
- [ ] the ln(2) constant has finite stored precision.
- [ ] arguments close to one may have reduced relative accuracy.
- [ ] range-reduction operations may introduce rounding errors.
- [ ] consecutive partial-sum convergence does not guarantee actual result accuracy.
- [ ] extreme normal and subnormal inputs have not been comprehensively tested.
- [ ] non-finite input validation may be unreliable under fast-math optimizations.

**complexity**

- time: O(n³ + k)
- auxiliary space: O(1)

where n is the number of series iterations and k is the number of range-reduction steps.

### log()

**supported behaviour**

- logarithms of positive real arguments.
- positive real bases other than one.
- bases between zero and one.
- domain validation.
- change-of-base computation using ln().

**known limitations**

- [ ] inherits the numerical limitations of ln().
- [ ] bases close to one may amplify numerical errors.
- [ ] conversion to a common return type may cause precision loss.
- [ ] conversion may cause a valid base close to one to become indistinguishable from one.
- [ ] final division overflow and underflow are not explicitly detected.

**complexity**

- time: O(p³ + q³ + k₁ + k₂)
- auxiliary space: O(1)

where p and q are the iteration counts of the two logarithmic evaluations and k₁ and k₂ are their respective range-reduction counts.

### log2(), log10()

**supported behaviour**

- base-two and base-ten logarithms.
- computation delegated to log().
- template-based return type deduction.

**known limitations**

- [ ] inherit the numerical limitations of log() and ln().
- [ ] constant logarithms are recalculated on each invocation.
- [ ] specialized base-two and base-ten algorithms are not implemented.
- [ ] exact results for all representable powers of two or ten are not guaranteed.

**complexity**

- time: O(n³ + k)
- auxiliary space: O(1)

### exp2(), exp10()

**supported behaviour**

- base-two and base-ten exponentiation.
- positive, negative, and zero real exponents within the supported numerical range.
- computation using exp() and ln().
- template-based return type deduction.

**known limitations**

- [ ] inherit the numerical limitations of exp() and ln().
- [ ] constant logarithms are recalculated on each invocation.
- [ ] specialized base-two and base-ten algorithms are not implemented.
- [ ] intermediate exponent multiplication may overflow.
- [ ] negative exponents may suffer cancellation in exp().
- [ ] exact results for integer exponents are not guaranteed.
- [ ] final result overflow and underflow are not explicitly detected.

**complexity**

- time: O(n³), treating constant logarithm evaluation as fixed overhead.
- auxiliary space: O(1)

## roots

### nth_root()

**supported behaviour**

- positive and negative non-zero integer root indices.
- positive real radicands.
- negative radicands with odd root indices.
- reciprocal roots through negative root indices.
- zero radicands with positive root indices.
- domain and non-finite input validation.
- template-based return type deduction.
- computation delegated to power_d().

**known limitations**

- [ ] inherits the numerical limitations of power_d(), exp(), and ln().
- [ ] complex roots are not supported.
- [ ] non-integral root indices may be implicitly converted to int.
- [ ] reciprocal exponent calculation introduces floating-point rounding.
- [ ] large-magnitude root indices may lose precision.
- [ ] large integral radicands may lose precision when converted to double.
- [ ] perfect roots are not guaranteed to produce exact results.
- [ ] index-one roots are not handled through a direct-return optimization.
- [ ] specialized iterative root algorithms are not implemented.
- [ ] intermediate and final overflow and underflow are not explicitly detected.
- [ ] signed zero is not preserved.

**complexity**

- time: O(p³ + q³ + k)
- auxiliary space: O(1)

### sqrt()

**supported behaviour**

- principal square roots of non-negative real numbers.
- domain validation.
- computation delegated to nth_root(a, 2).

**known limitations**

- [ ] inherits the numerical limitations of nth_root().
- [ ] specialized square root algorithms are not implemented.
- [ ] exact results for perfect squares are not guaranteed.
- [ ] negative zero is not preserved.
- [ ] complex square roots are not supported.

**complexity**

- time: O(p³ + q³ + k)
- auxiliary space: O(1)

### cbrt()

**supported behaviour**

- real cube roots of positive, negative, and zero real numbers.
- computation delegated to nth_root(a, 3).

**known limitations**

- [ ] inherits the numerical limitations of nth_root().
- [ ] specialized cube root algorithms are not implemented.
- [ ] exact results for perfect cubes are not guaranteed.
- [ ] negative zero is not preserved.
- [ ] complex cube roots are not supported.

**complexity**

- time: O(p³ + q³ + k)
- auxiliary space: O(1)

## rounding

not implemented.

- [ ] trunc()
- [ ] floor()
- [ ] ceil()
- [ ] round()

## comparison

not implemented.

- [ ] min()
- [ ] max()
- [ ] clamp()

## general limitations

- [ ] arbitrary-precision arithmetic is not implemented.
- [ ] consistent arithmetic type constraints across all functions.
- [ ] consistent exception handling across all submodules.
- [ ] comprehensive IEEE 754 special-value handling.
- [ ] consistent signed and unsigned arithmetic semantics.
- [ ] comprehensive integer overflow protection.
- [ ] comprehensive floating-point overflow and underflow protection.
- [ ] configurable numerical tolerances.
- [ ] configurable iteration limits.
- [ ] relative and absolute numerical error analysis.
- [ ] unit testing across different compilers and architectures.
- [ ] address sanitizer testing.
- [ ] undefined behaviour sanitizer testing.
- [ ] standalone compilation of individual headers.
- [ ] review circular dependencies between powers and exponential submodules.
- [ ] execution time and memory benchmarking.
- [ ] verification under different compiler optimization levels.

## testing status

- implemented functions: 28/40
- implementation progress: 70%
- tested functions: 28/28
- tests passed: 373/373
- tests failed: 0
- current test success rate: 100%
- numerical robustness: not verified
- sanitizer testing: pending

all unchecked limitations represent unresolved or unverified items. passing the current test suite does not mark these limitations as resolved.