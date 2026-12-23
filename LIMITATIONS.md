# limitations

## testing summary

| submodule | tests passed | tests failed |
|---|---:|---:|
| basic | 42 | 0 |
| integer | 11 | 0 |
| powers | 9 | 0 |
| exponential | 10 | 0 |
| **total** | **72** | **0** |

- implemented functions: 15
- tested functions: 15
- initial test suite: passed
- sanitizer testing: pending
- numerical robustness: not fully verified

passing the initial test suite does not guarantee correctness across all possible inputs.

## arithmetic

### basic

#### sigma()

supported:
- integer lower and upper limits
- negative limits
- inclusive summation
- empty summation (returns 0)
- single-term summation
- integer and floating-point return types
- functions and capturing lambdas

known limitations:
- [ ] handle accumulator overflow
- [ ] handle upper limit equal to INT_MAX
- [ ] improve floating-point accumulation precision
- [ ] enforce supported callable return types
- [ ] support wider integer index types

complexity:
- time: O(n), excluding callable evaluation cost
- auxiliary space: O(1), excluding callable storage
- n = max(0, ul - ll + 1)

status:
- implemented: yes
- tested: yes
- tests passed: 7/7
- numerically robust: not verified

### integer

#### factorial()

supported:
- non-negative integer inputs
- zero factorial (returns 1)
- negative input validation
- overflow detection before multiplication
- exact integer results within the representable range

known limitations:
- [ ] support exact factorials beyond 20! on 64-bit systems
- [ ] enforce integer-only inputs to prevent implicit floating-point conversions
- [ ] support arbitrary-precision integers

complexity:
- time: O(n) for representable results
- auxiliary space: O(1)
- n = input value

status:
- implemented: yes
- tested: yes
- tests passed: 6/6
- numerically robust: not verified

#### factorial_d()

supported:
- non-negative integer inputs
- zero factorial (returns 1)
- negative input validation
- overflow detection before multiplication
- larger factorials using long double

known limitations:
- [ ] improve floating-point precision
- [ ] support factorials beyond the representable range of long double
- [ ] enforce integer-only inputs
- [ ] account for platform-dependent long double precision and range

complexity:
- time: O(n) for representable results
- auxiliary space: O(1)
- n = input value

status:
- implemented: yes
- tested: yes
- tests passed: 5/5
- numerically robust: not verified

### powers

#### power()

supported:
- positive integer exponents
- negative integer exponents
- zero exponents
- positive and negative bases
- floating-point bases
- zero base with positive exponents
- zero raised to zero (returns 1 by convention)
- zero base with negative exponents (throws domain_error)

known limitations:
- [ ] handle floating-point overflow
- [ ] handle floating-point underflow
- [ ] handle exponent equal to INT_MAX
- [ ] handle exponent equal to INT_MIN
- [ ] reduce accumulated floating-point rounding errors
- [ ] improve time complexity using exponentiation by squaring
- [ ] handle NaN and infinity explicitly
- [ ] support wider integer exponent types
- [ ] generalize base and return types using templates
- [ ] enforce integer-only exponents

complexity:
- time: O(|b|) in the general case
- auxiliary space: O(1)
- b = exponent

status:
- implemented: yes
- tested: yes
- tests passed: 9/9
- numerically robust: not verified

### exponential

#### exp()

supported:
- positive, negative and zero inputs within a limited numerical range
- integer and floating-point inputs
- template-based input and return types
- integer inputs returning double
- floating-point inputs preserving their respective return types
- maclaurin series approximation
- dynamic upper limit for summation
- type-dependent relative tolerance using machine epsilon
- maximum iteration limit of 1000
- exception handling when convergence fails
- reuse of existing arithmetic functions without cmath

dependencies:
- sigma()
- power()
- factorial_d()
- abs()

known limitations:
- [ ] eliminate repeated calculation of previously evaluated terms
- [ ] improve time complexity
- [ ] prevent intermediate overflow in power()
- [ ] prevent intermediate overflow in factorial_d()
- [ ] handle floating-point overflow and underflow
- [ ] reduce cancellation errors for negative inputs
- [ ] implement range reduction for large inputs
- [ ] handle NaN and infinity explicitly
- [ ] improve numerical stability
- [ ] verify actual approximation error rather than relying solely on consecutive sum differences
- [ ] generalize power() to preserve long double precision
- [ ] verify numerical accuracy across all supported return types
- [ ] improve convergence failure handling

complexity:
- time: O(n³) with current dependency implementations
- auxiliary space: O(1)
- n = final upper limit of the maclaurin series

status:
- implemented: yes
- tested: yes
- tests passed: 10/10
- numerically robust: not verified