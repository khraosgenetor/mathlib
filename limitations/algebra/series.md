# series limitations

the series submodule provides finite arithmetic and geometric progression sums, endpoint-based arithmetic progression sums, and convergent infinite geometric progression sums.

## implementation status

| function | implemented | time complexity | auxiliary space |
| --- | :---: | --- | --- |
| `arithmeticSum()` | ☑ | O(1) | O(1) |
| `arithmeticSumFromTerms()` | ☑ | O(1) | O(1) |
| `geometricSum()` | ☑ | O(log n) | O(1) |
| `infiniteGeometricSum()` | ☑ | O(1) | O(1) |
| **total** | **4/4 (100%)** | | |

## supported behaviour

- finite arithmetic progression sums based on the first term and common difference.
- arithmetic progression sums based on the first and last terms.
- finite geometric progression sums based on the first term and common ratio.
- infinite geometric progression sums for ratios strictly satisfying `-1 < r < 1`.
- mixed numeric operand types through `mathlib::common_numeric_type_t`.
- dynamic promotion of fractional endpoint-based arithmetic sums.
- empty finite sums, single-term progressions, and selected special cases.

## return-type policy

`arithmeticSum()`, `geometricSum()` and `infiniteGeometricSum()` return the common numeric type of their operands.

`arithmeticSumFromTerms()` uses `PromotedSeriesScalar<T>`.

- for integral common numeric types, the return type is `std::variant<T, double>`.
- integral results retain their original promoted integer representation when representable.
- fractional results are promoted to `double`.
- floating-point common numeric types are retained without variant wrapping.
- dynamic promotion handles fractional results, not integer overflow.

## arithmeticSum()

the arithmetic progression sum is calculated using the first term, common difference and number of terms.

the implementation reuses `arithmeticTerm()` to calculate the final term before delegating to `arithmeticSumFromTerms()`.

### limitations

- negative term counts throw `std::invalid_argument`.
- a zero term count returns zero.
- a single-term progression returns the first term.
- calculating the last term may cause intermediate integer overflow.
- integral arithmetic assumes representable intermediate and final results.
- floating-point endpoint calculation and summation may introduce rounding errors.
- a representable final sum does not guarantee that the intermediate last term is representable.

## arithmeticSumFromTerms()

the endpoint-based arithmetic progression sum uses the first term, last term and number of terms.

integral calculations use parity-aware division to reduce unnecessary intermediate overflow. odd term counts are handled by splitting the endpoints into integer halves and remainders.

### limitations

- negative term counts throw `std::invalid_argument`.
- a zero term count returns zero.
- unequal endpoints for a single-term progression throw `std::invalid_argument`.
- endpoint equality is evaluated after numeric promotion.
- fractional sums with integral endpoints require promotion to `double`.
- promoted results may lose precision for sufficiently large integer inputs.
- parity-aware calculation reduces, but does not eliminate, intermediate overflow.
- automatic overflow detection and arbitrary-precision arithmetic are not implemented.

## geometricSum()

finite geometric sums are calculated using iterative summation by squaring.

the algorithm avoids division and does not require the closed-form subtraction of neighbouring powers. this reduces the specific cancellation problem associated with common ratios close to one.

### limitations

- negative term counts throw `std::invalid_argument`.
- empty sums and zero initial terms return zero.
- common ratios of zero, one and negative one use dedicated shortcuts.
- integral calculations do not undergo unnecessary floating-point conversion.
- intermediate block powers, block sums and prefix products may overflow or underflow.
- representable final results are not guaranteed to have representable intermediate values.
- floating-point cancellation, rounding and precision loss remain possible.
- floating-point accuracy is not guaranteed to be correctly rounded.
- non-finite input handling is not standardized.

## infiniteGeometricSum()

the infinite geometric progression sum uses the closed-form expression `a / (1 - r)`.

### limitations

- convergence is restricted to common ratios satisfying `-1 < r < 1`.
- ratios outside the accepted interval throw `std::domain_error`.
- integral ratios are accepted only when equal to zero.
- NaN and infinite floating-point ratios are rejected.
- the strict convergence requirement also applies to zero initial terms.
- mathematically convergent zero progressions with finite ratios outside the accepted interval are not currently supported.
- ratios sufficiently close to one may produce results outside the representable floating-point range.
- non-finite first-term handling is not explicitly validated.

## verification

- [x] finite arithmetic progression implementation
- [x] endpoint-based arithmetic progression implementation
- [x] fractional-result promotion
- [x] parity-aware arithmetic sum calculation
- [x] finite geometric progression implementation
- [x] division-free geometric summation by squaring
- [x] infinite geometric progression implementation
- [x] convergence validation
- [ ] CI confirmation of series regression and recurrence-based tests
- [ ] comprehensive intermediate overflow detection
- [ ] comprehensive floating-point boundary testing
- [ ] sanitizer and cross-platform verification
- [ ] performance benchmarking

test results are pending CI verification. implementation status does not imply complete numerical validation.

## pending extensions

- endpoint-based geometric progression sums with explicit ratio disambiguation.
- inverse arithmetic and geometric progression calculations.
- harmonic progression operations.
- general series convergence analysis.
- exact rational and arbitrary-precision series arithmetic.
- adaptive numerical stability and overflow protection.

these extensions are outside the current four-function series implementation scope.

## navigation

[return to algebra limitations](README.md)

[return to limitations index](../README.md)