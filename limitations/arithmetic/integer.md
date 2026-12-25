# integer arithmetic — known limitations

## implementation status

| function        | implemented | documented | tested |
| --------------- | ----------- | ---------- | ------ |
| `factorial()`   | yes         | yes        | yes    |
| `factorial_d()` | yes         | yes        | yes    |
| `gcd()`         | yes         | yes        | yes    |
| `lcm()`         | yes         | yes        | yes    |
| `isPrime()`     | yes         | yes        | yes    |
| `isEven()`      | yes         | yes        | yes    |
| `isOdd()`       | yes         | yes        | yes    |

implementation: 7/7 (100%)

runtime verification: 171/171 (100%)

## general limitations

- supported integer ranges depend on platform-specific type widths.
- arbitrary-precision integer arithmetic is not implemented.
- factorial functions accept `int` parameters and may implicitly convert other numeric types.
- integer predicates reject boolean and non-integral types at compile time.
- `gcd()` and `lcm()` use `std::common_type_t` rather than the custom numeric promotion system.
- compile-time evaluation through `constexpr` is not currently supported.
- comprehensive cross-platform, sanitizer and performance testing remains pending.

## factorial()

### supported behaviour

- computes exact factorials of non-negative integers within the supported range.
- returns `unsigned long long`.
- returns one for zero.
- throws `std::invalid_argument` for negative inputs.
- throws `std::overflow_error` when the result exceeds the representable range.
- checks for overflow before multiplication.

### known limitations

- supports only inputs from 0 to 20 on platforms with 64-bit `unsigned long long`.
- floating-point arguments may be implicitly truncated.
- arguments outside the representable `int` range are not safely validated before conversion.
- arbitrary-precision factorials are not supported.

### complexity

- time: O(n).
- auxiliary space: O(1).

## factorial_d()

### supported behaviour

- computes factorials using `long double`.
- supports larger factorials than `factorial()`.
- returns one for zero.
- rejects negative inputs.
- checks for overflow before multiplication.

### known limitations

- large factorials may lose exact integer precision.
- maximum supported input depends on the platform's `long double` representation.
- rounding errors may accumulate during repeated multiplication.
- floating-point arguments may be implicitly truncated.
- arguments outside the representable `int` range are not safely validated before conversion.
- fractional factorials and gamma-function evaluation are not supported.

### complexity

- time: O(n).
- auxiliary space: O(1).

## gcd()

### supported behaviour

- computes the greatest common divisor using the recursive Euclidean algorithm.
- supports signed and unsigned integral operands.
- supports mixed integral types.
- converts negative operands to unsigned magnitudes.
- handles minimum signed integer magnitudes without signed overflow.
- returns zero when both operands are zero.
- returns the magnitude of the non-zero operand when the other operand is zero.
- returns the unsigned equivalent of the common operand type.

### known limitations

- floating-point, boolean and non-integral operands are rejected.
- invalid template arguments may produce type-trait diagnostics before reaching the static assertion.
- return type is always unsigned.
- return type may vary according to platform-specific integer widths.
- recursive evaluation requires additional call-stack storage.
- iterative and binary GCD algorithms are not implemented.
- arbitrary-precision operands are not supported.

### complexity

for non-zero operands, let m = min(|a|, |b|).

- time: O(1 + log(m)).
- auxiliary space: O(1 + log(m)).
- zero-operand cases: O(1) time and auxiliary space.

## lcm()

### supported behaviour

- computes the least common multiple using `gcd()`.
- supports signed, unsigned and mixed integral operands.
- converts negative operands to unsigned magnitudes.
- returns zero when either operand is zero.
- performs division before multiplication to reduce intermediate overflow.
- checks multiplication against the maximum representable return value.
- throws `std::overflow_error` when the result cannot be represented.
- returns the unsigned equivalent of the common operand type.

### known limitations

- results remain restricted to the representable unsigned return range.
- mathematically valid results exceeding that range cannot be returned.
- floating-point, boolean and non-integral operands are rejected.
- invalid template arguments may produce type-trait diagnostics before reaching the static assertion.
- return type is always unsigned.
- inherits recursive call-stack requirements from `gcd()`.
- arbitrary-precision results are not supported.

### complexity

for non-zero operands, let m = min(|a|, |b|).

- time: O(1 + log(m)).
- auxiliary space: O(1 + log(m)).
- zero-operand cases: O(1) time and auxiliary space.

## isPrime()

### supported behaviour

- determines whether an integer is prime using trial division.
- supports signed and unsigned integral types.
- returns false for negative integers, zero and one.
- handles two separately.
- rejects all other even integers immediately.
- checks only odd potential divisors.
- terminates immediately upon finding a divisor.
- uses integer division to avoid multiplication overflow in the divisor search condition.
- does not require floating-point square root evaluation.

### known limitations

- trial division is computationally expensive for large prime numbers.
- large composite numbers with large prime factors may also require significant computation time.
- Miller–Rabin and other advanced primality testing algorithms are not implemented.
- no prime caching or precomputed prime tables are used.
- no execution-time limit is enforced.
- arbitrary-precision primality testing is not supported.
- boolean and non-integral inputs are rejected.

### complexity

- best-case time: O(1).
- worst-case time: O(sqrt(n)).
- auxiliary space: O(1).

## isOdd()

### supported behaviour

- determines whether an integer is not divisible by two.
- uses the built-in remainder operator.
- supports positive and negative integers.
- classifies zero as not odd.
- supports signed and unsigned integral types.
- supports the entire representable input range.
- returns a boolean value.

### known limitations

- boolean and non-integral inputs are rejected.
- floating-point values are not accepted, even when mathematically integral.
- arbitrary-precision integer types are not supported.
- compile-time evaluation through `constexpr` is not currently supported.

### complexity

- time: O(1).
- auxiliary space: O(1).

## isEven()

### supported behaviour

- determines whether an integer is divisible by two.
- delegates evaluation to `isOdd()` using logical negation.
- supports positive and negative integers.
- classifies zero as even.
- supports signed and unsigned integral types.
- supports the entire representable input range.
- returns a boolean value.

### known limitations

- inherits the input restrictions of `isOdd()`.
- boolean and non-integral inputs are rejected.
- floating-point values are not accepted, even when mathematically integral.
- arbitrary-precision integer types are not supported.
- compile-time evaluation through `constexpr` is not currently supported.

### complexity

- time: O(1).
- auxiliary space: O(1).

## testing coverage

| function        | runtime checks |  passed |
| --------------- | -------------: | ------: |
| `factorial()`   |              6 |       6 |
| `factorial_d()` |              5 |       5 |
| `gcd()`         |             40 |      40 |
| `lcm()`         |             40 |      40 |
| `isPrime()`     |             40 |      40 |
| `isEven()`      |             20 |      20 |
| `isOdd()`       |             20 |      20 |
| **total**       |        **171** | **171** |

verification includes:

- standard numerical inputs.
- negative operands and zero.
- mixed integral types.
- integer representation boundaries.
- minimum signed integer magnitudes.
- maximum unsigned integer values.
- overflow detection.
- exception handling.
- return-type verification.
- mathematical identities.
- standard-library reference comparisons.
- independent primality reference comparisons.
- parity consistency.

### aggregate verification

| test category         |     input cases |
| --------------------- | --------------: |
| GCD identities        |    40,401 pairs |
| LCM identities        |    40,401 pairs |
| primality reference   | 10,101 integers |
| even parity identity  | 20,001 integers |
| odd parity identities | 20,001 integers |
| **total**             |     **130,905** |

aggregate verification loops count as individual reported checks rather than counting every evaluated input separately.

passing all current tests does not guarantee correctness for every possible input, compiler or platform.

## pending improvements

- [ ] arbitrary-precision integer support.
- [ ] safer factorial argument validation.
- [ ] iterative GCD implementation.
- [ ] shared unsigned magnitude conversion utility.
- [ ] advanced primality testing algorithms.
- [ ] constexpr support where applicable.
- [ ] improved template constraints and diagnostic messages.
- [ ] negative compilation tests for integer functions.
- [ ] additional mixed-type boundary testing.
- [ ] randomized property-based testing.
- [ ] sanitizer testing.
- [ ] cross-platform and cross-compiler verification.
- [ ] performance benchmarking.

---

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)
