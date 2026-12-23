# rounding function limitations

## implementation status

| function | status |
|---|---|
| `trunc()` | implemented |
| `floor()` | implemented |
| `ceil()` | implemented |
| `round()` | implemented |
| `box()` | implemented |
| `frac()` | implemented |

implementation: 6/6 (100%)

## general limitations

- rounding functions preserve the original input type.
- floating-point rounding relies on conversion to long long.
- supported floating-point input ranges are restricted by the representable range of long long.
- floating-point values outside the supported range are rejected even when they already represent whole numbers.
- arbitrary-precision arithmetic is not supported.
- boolean inputs are not explicitly excluded.
- signed-zero preservation is not guaranteed.
- floating-point results are subject to rounding and precision loss.
- all dependent rounding functions inherit relevant restrictions from `trunc()`.

## trunc()

### supported behaviour

- removes the fractional component of a numeric input.
- rounds toward zero.
- returns integral inputs unchanged.
- preserves the original input type.
- rejects NaN and infinity with `std::domain_error`.
- rejects floating-point inputs outside the supported integer range with `std::overflow_error`.
- validates the floating-point input before conversion to long long.

### known limitations

- floating-point inputs must lie within the supported long long conversion range.
- on conventional platforms with 64-bit two's-complement long long, the supported floating-point interval is [-2⁶³, 2⁶³).
- floating-point inputs outside this interval are rejected even if no fractional component exists.
- the upper-bound calculation assumes a conventional signed integer representation.
- range validation depends on the precision of long double.
- conversion back to the original floating-point type may introduce rounding.
- negative floating-point zero is converted to positive zero.
- negative fractional inputs between negative one and zero produce positive zero.
- behaviour differs from standard library truncation functions for non-finite and sufficiently large floating-point inputs.
- boolean inputs are accepted as integral values.

### complexity

- time: O(1)
- auxiliary space: O(1)

## floor()

### supported behaviour

- computes the greatest integer less than or equal to the input.
- rounds toward negative infinity.
- returns integral inputs unchanged.
- delegates initial truncation to `trunc()`.
- adjusts negative fractional inputs by subtracting one from the truncated value.
- preserves the original input type.

### known limitations

- inherits relevant domain and range restrictions from `trunc()`.
- floating-point inputs outside the supported long long range are rejected.
- subtraction of one is performed using the original numeric type.
- sufficiently large floating-point values may not distinguish consecutive mathematical integers.
- signed-zero preservation is not guaranteed.
- exceptions from `trunc()` propagate to the caller.
- NaN and infinity are rejected rather than returned unchanged.

### complexity

- time: O(1)
- auxiliary space: O(1)

## ceil()

### supported behaviour

- computes the smallest integer greater than or equal to the input.
- rounds toward positive infinity.
- returns integral inputs unchanged.
- delegates initial truncation to `trunc()`.
- adjusts positive fractional inputs by adding one to the truncated value.
- preserves the original input type.

### known limitations

- inherits relevant domain and range restrictions from `trunc()`.
- floating-point inputs outside the supported long long range are rejected.
- addition of one is performed using the original numeric type.
- sufficiently large floating-point values may not distinguish consecutive mathematical integers.
- negative fractional inputs between negative one and zero produce positive zero rather than negative zero.
- signed-zero preservation is not guaranteed.
- exceptions from `trunc()` propagate to the caller.
- NaN and infinity are rejected rather than returned unchanged.

### complexity

- time: O(1)
- auxiliary space: O(1)

## round()

### supported behaviour

- rounds a numeric input to the nearest integer.
- resolves halfway cases away from zero.
- returns integral inputs unchanged.
- delegates initial truncation to `trunc()`.
- uses `abs()` to determine the magnitude of the fractional component.
- uses `sgn()` to determine the direction of adjustment.
- preserves the original input type.

### known limitations

- inherits relevant domain and range restrictions from `trunc()`.
- inherits relevant limitations from `abs()` and `sgn()`.
- rounding is performed on the represented floating-point value rather than its intended decimal representation.
- inputs near halfway boundaries may already contain floating-point representation errors.
- alternative rounding modes are not supported.
- rounding halfway cases toward even is not implemented.
- decimal-place rounding is not implemented.
- significant-figure rounding is not implemented.
- signed-zero preservation is not guaranteed.
- exceptions from dependent functions propagate to the caller.

### complexity

- time: O(1)
- auxiliary space: O(1)

## box()

### supported behaviour

- implements the greatest integer function.
- delegates computation directly to `floor()`.
- returns integral inputs unchanged.
- preserves the original input type.

### known limitations

- inherits all relevant limitations from `floor()` and `trunc()`.
- does not provide an independent rounding algorithm.
- floating-point inputs outside the supported long long range are rejected.
- NaN and infinity are rejected.
- signed-zero preservation is not guaranteed.

### complexity

- time: O(1)
- auxiliary space: O(1)

## frac()

### supported behaviour

- computes the fractional part of a numeric input.
- evaluates the input minus its greatest integer value.
- returns zero for integral inputs.
- supports positive and negative fractional inputs.
- preserves the original input type.
- delegates greatest integer calculation to `floor()`.

### known limitations

- inherits relevant domain and range restrictions from `floor()` and `trunc()`.
- floating-point subtraction may introduce rounding errors.
- the mathematical fractional part lies within the interval [0, 1).
- floating-point rounding may cause the computed result to equal one for sufficiently small negative inputs.
- exact preservation of very small fractional components is not guaranteed.
- reconstruction of the original input from its integer and fractional components is subject to floating-point precision.
- signed-zero behaviour is not standardized.
- NaN and infinity are rejected through dependent functions.
- exceptions from `floor()` propagate to the caller.

### complexity

- time: O(1)
- auxiliary space: O(1)

## testing coverage

| category | passing tests |
|---|---:|
| `trunc()` | 18 |
| `floor()` | 15 |
| `ceil()` | 15 |
| `round()` | 22 |
| `box()` | 8 |
| `frac()` | 12 |
| return type verification | 12 |
| exception verification | 12 |
| mathematical identities | 6 |
| additional halfway cases | 6 |
| additional integer boundary cases | 8 |
| additional small-magnitude inputs | 8 |
| additional integral limit cases | 6 |
| additional fractional precision cases | 2 |
| total | 150 |

all 150 tests have passed on the current development environment.

### testing limitations

- selected rounding functions have been compared against standard library reference implementations.
- mathematical identity tests cover selected finite input intervals.
- halfway cases and integer boundaries have received additional testing.
- fractional precision tests explicitly document cases where `frac()` returns one due to floating-point rounding.
- passing precision limitation tests does not imply mathematical correctness for those cases.
- signed-zero preservation has not been comprehensively verified.
- floating-point values near the supported long long conversion boundaries require additional testing.
- platform-dependent floating-point representations require further verification.

## pending improvements

- [ ] enforce numeric input restrictions
- [ ] exclude boolean inputs
- [ ] remove dependence on long long conversion for floating-point truncation
- [ ] support the full finite floating-point input range
- [ ] improve portability of integer range validation
- [ ] standardize signed-zero preservation
- [ ] standardize NaN and infinity handling
- [ ] improve fractional part precision near integer boundaries
- [ ] evaluate additional rounding modes
- [ ] evaluate decimal-place rounding
- [ ] evaluate significant-figure rounding
- [ ] expand floating-point boundary testing
- [ ] expand signed-zero testing
- [ ] verify standalone header compilation
- [ ] perform sanitizer testing
- [ ] perform cross-platform testing
- [ ] benchmark computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)