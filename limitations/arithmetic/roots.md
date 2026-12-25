# root function limitations

## implementation status

| function | status |
|---|---|
| `nth_root()` | implemented |
| `sqrt()` | implemented |
| `cbrt()` | implemented |

implementation: 3/3 (100%)

## general limitations

- root calculations are restricted to real-valued results.
- complex-valued roots are not supported.
- arbitrary-precision arithmetic is not supported.
- root calculations depend on real exponentiation.
- numerical accuracy depends on the underlying floating-point representation.
- integral inputs may lose precision during conversion to double.
- overflow and underflow are not comprehensively detected.
- numeric promotion is not yet integrated with the core type system.
- all root functions inherit relevant limitations from `power_d()`, `exp()`, and `ln()`.

## nth_root()

### supported behaviour

- computes the real nth root of a numeric input.
- accepts positive and negative integer root indices.
- supports positive radicands.
- supports negative radicands when the root index is odd.
- rejects negative radicands when the root index is even.
- rejects a root index of zero with `std::domain_error`.
- returns zero for a zero radicand and positive root index.
- rejects a zero radicand with a negative root index.
- evaluates negative root indices as reciprocal roots.
- integral radicands produce double results.
- floating-point radicands retain their original type.
- evaluates the root using `power_d()` with a reciprocal exponent.
- restores the negative sign for supported negative radicands.

### known limitations

- root indices are restricted to int.
- fractional root indices are not supported.
- fractional arguments supplied as root indices may be implicitly truncated.
- out-of-range root index conversions are not explicitly validated.
- complex-valued results are not supported.
- the reciprocal of the root index is represented using floating-point arithmetic.
- large root indices may introduce precision loss during conversion and reciprocal calculation.
- rounding of the reciprocal exponent may affect the accuracy of the resulting root.
- exact roots of perfect integer powers are not guaranteed.
- integral radicands may lose precision before exponentiation.
- inherits numerical cancellation and convergence limitations from `power_d()`, `exp()`, and `ln()`.
- negative root indices use the signed reciprocal index directly through `power_d()`; final overflow or underflow remains possible.
- extreme radicands and root indices have not been exhaustively tested.
- non-finite radicands are rejected indirectly through `power_d()`.
- exceptions from dependent exponentiation and logarithmic functions may propagate to the caller.
- signed-zero behaviour is not standardized.
- specialized root-finding algorithms are not implemented.

### complexity

- time: O(1 + p + q + log²(1 + |k₁|) + log(1 + |k₂|))
- auxiliary space: O(1)

where:

- p represents the number of logarithmic series terms evaluated.
- q represents the number of exponential series terms evaluated.
- k₁ and k₂ represent the logarithmic and exponential range-reduction exponents.

special cases may terminate in constant time.

## sqrt()

### supported behaviour

- computes the principal real square root of a non-negative input.
- delegates computation to `nth_root()` with a root index of two.
- returns zero for an input of zero.
- rejects negative inputs with `std::domain_error`.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `nth_root()`.
- negative radicands are not supported.
- complex square roots are not supported.
- does not use a specialized square root algorithm.
- newton-raphson iteration and binary root algorithms are not implemented.
- exact results for perfect squares are not guaranteed.
- integral inputs may lose precision during conversion to double.
- numerical accuracy for very small positive inputs remains subject to rounding and underflow.
- non-negativity of the computed result is not independently enforced after exponentiation.
- extreme positive inputs and subnormal values require additional verification.
- non-finite input handling is inherited from dependent functions.
- computational overhead is greater than that of a specialized constant-precision square root implementation.

### complexity

- time: O(1 + p + q + log²(1 + |k₁|) + log(1 + |k₂|))
- auxiliary space: O(1)

the complexity is inherited from `nth_root()`.

## cbrt()

### supported behaviour

- computes the real cube root of a numeric input.
- delegates computation to `nth_root()` with a root index of three.
- supports positive, negative, and zero inputs.
- restores the negative sign when evaluating negative radicands.
- integral inputs produce double results.
- floating-point inputs retain their original type.

### known limitations

- inherits relevant limitations from `nth_root()`.
- only the real cube root is returned.
- complex cube roots are not supported.
- does not use a specialized cube root algorithm.
- the reciprocal exponent of one-third cannot generally be represented exactly in binary floating-point arithmetic.
- approximation of the reciprocal exponent may introduce additional numerical errors.
- exact results for perfect cubes are not guaranteed.
- integral inputs may lose precision during conversion to double.
- numerical accuracy for very small non-zero inputs remains subject to rounding and underflow.
- sign correctness depends on the accuracy of the underlying exponentiation result.
- extreme positive and negative inputs require additional verification.
- non-finite input handling is inherited from dependent functions.
- computational overhead is greater than that of a specialized cube root implementation.

### complexity

- time: O(1 + p + q + log²(1 + |k₁|) + log(1 + |k₂|))
- auxiliary space: O(1)

the complexity is inherited from `nth_root()`.

## testing coverage

| function or category | passing tests |
|---|---:|
| `nth_root()` | 37 |
| `sqrt()` | 18 |
| `cbrt()` | 19 |
| mathematical identities | 8 |
| total | 82 |

all 82 tests have passed on the current development environment.

### testing limitations

- passing tests do not guarantee correctly rounded root calculations.
- extreme root indices have not been exhaustively tested.
- subnormal radicands require additional verification.
- numerical accuracy near representable range boundaries has not been comprehensively measured.
- root accuracy depends on the numerical stability of the underlying exponential and logarithmic functions.
- maximum absolute and relative approximation errors remain unverified.

## pending improvements

- [ ] integrate core numeric promotion
- [x] enforce numeric input restrictions for radicands; reject bool indices
- [ ] enforce integral root index restrictions
- [ ] improve reciprocal exponent precision
- [ ] improve exact perfect-power root handling
- [ ] evaluate specialized square root algorithms
- [ ] evaluate specialized cube root algorithms
- [ ] evaluate general iterative nth root algorithms
- [ ] reduce dependence on exponential and logarithmic approximations
- [ ] implement overflow and underflow detection
- [ ] standardize NaN, infinity, and signed-zero handling
- [ ] expand extreme root index testing
- [ ] expand subnormal input testing
- [ ] expand numerical boundary testing
- [ ] verify standalone header compilation
- [ ] perform sanitizer testing
- [ ] perform cross-platform testing
- [ ] benchmark numerical accuracy and computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)