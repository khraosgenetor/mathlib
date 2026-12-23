# basic arithmetic limitations

## implementation status

| function | status |
|---|---|
| `add()` | implemented |
| `subtract()` | implemented |
| `diff()` | implemented |
| `mul()` | implemented |
| `div()` | implemented |
| `mod()` | implemented |
| `reciprocal()` | implemented |
| `abs()` | implemented |
| `sgn()` | implemented |
| `negate()` | implemented |
| `sigma()` | implemented |
| `pi()` | implemented |

implementation: 12/12 (100%)

## general limitations

- numeric promotion currently relies on standard c++ common-type rules.
- mixed signedness is not consistently handled.
- boolean and other non-arithmetic scalar operands are rejected at compile time.
- boolean summation/product bounds and callable results are rejected.
- arithmetic overflow and underflow are not checked.
- floating-point precision depends on the underlying numeric type.
- non-finite input handling is not standardized.

## add()

### known limitations

- signed integer overflow may result in undefined behaviour.
- unsigned integer overflow wraps around.
- mixed signed and unsigned operands may produce unexpected results.
- floating-point addition may lose precision when operands have significantly different magnitudes.
- no overflow or underflow detection is performed.

### complexity

- time: O(1)
- auxiliary space: O(1)

## subtract()

### known limitations

- signed integer overflow may result in undefined behaviour.
- unsigned subtraction may wrap around when the result is negative.
- mixed signedness may produce unexpected results.
- subtraction of nearly equal floating-point values may cause catastrophic cancellation.

### complexity

- time: O(1)
- auxiliary space: O(1)

## diff()

### known limitations

- inherits limitations from `subtract()` and `abs()`.
- intermediate subtraction may overflow before the absolute value is evaluated.
- unsigned subtraction may wrap around and produce an incorrect absolute difference.
- the mathematical difference between two representable values may not be representable in the resulting type.

### complexity

- time: O(1)
- auxiliary space: O(1)

## mul()

### known limitations

- signed integer multiplication may overflow.
- unsigned integer multiplication may wrap around.
- floating-point multiplication may overflow or underflow.
- mixed signedness may produce unexpected results.
- no range validation is performed.

### complexity

- time: O(1)
- auxiliary space: O(1)

## div()

### supported behaviour

- division by zero throws `std::invalid_argument`.
- integral operands return a variant containing either the common integral type or double.
- exact integral quotients retain the common integral type.
- fractional integral quotients are represented as double.
- floating-point division returns the common floating-point type.

### known limitations

- fractional integral results may lose precision during conversion to double.
- mixed signedness may produce incorrect mathematical results.
- division of the minimum signed integer by negative one may result in undefined behaviour.
- inherits limitations from `mod()` when determining whether an integral quotient is exact.
- callers must handle the variant return type for integral operands.
- non-finite floating-point inputs are not explicitly validated.
- floating-point overflow and underflow are not detected.

### complexity

- time: O(1)
- auxiliary space: O(1)

## mod()

### supported behaviour

- supports integral and floating-point operands.
- modulo by zero throws `std::invalid_argument`.
- computes a remainder using truncation toward zero rather than mathematical floor division.

### known limitations

- negative operands may produce negative remainders.
- the result is not necessarily a non-negative mathematical modulo.
- floating-point remainder calculation converts the quotient to long long.
- conversion of an out-of-range or non-finite floating-point quotient to long long may result in undefined behaviour.
- floating-point rounding may affect remainder accuracy.
- division of the minimum signed integer by negative one may result in undefined behaviour.
- mixed signedness may produce unexpected results.

### complexity

- time: O(1)
- auxiliary space: O(1)

## reciprocal()

### supported behaviour

- computes the multiplicative reciprocal of an input.
- delegates computation to `div()`.
- zero input throws `std::invalid_argument`.

### known limitations

- inherits all relevant limitations from `div()`.
- integral inputs produce a variant return type.
- reciprocals of large floating-point values may underflow.
- reciprocals of sufficiently small non-zero floating-point values may overflow.
- non-finite inputs are not explicitly validated.

### complexity

- time: O(1)
- auxiliary space: O(1)

## abs()

### known limitations

- the absolute value of the minimum signed integer may not be representable in the original type.
- negation of the minimum signed integer may result in undefined behaviour.
- unsigned inputs remain unchanged.
- negative floating-point zero is converted to positive zero.
- NaN currently produces zero because neither comparison against zero succeeds.
- return type remains identical to the input type.

### complexity

- time: O(1)
- auxiliary space: O(1)

## sgn()

### supported behaviour

- returns -1 for negative values.
- returns 0 for zero.
- returns 1 for positive values.
- returns int regardless of the input type.

### known limitations

- NaN currently produces zero.
- positive and negative floating-point zero are not distinguished.
- unsigned inputs cannot produce a negative sign.
- numeric input types are validated at compile time.

### complexity

- time: O(1)
- auxiliary space: O(1)

## negate()

### known limitations

- inherits limitations from `mul()`.
- negation of the minimum signed integer may result in undefined behaviour.
- unsigned inputs cannot represent negative mathematical results and may wrap around.
- return type remains identical to the input type.
- no range validation is performed.

### complexity

- time: O(1)
- auxiliary space: O(1)

## sigma()

### supported behaviour

- evaluates a finite mathematical summation.
- supports callable objects, lambda expressions, and compatible function pointers.
- includes both lower and upper integer bounds.
- returns zero for an empty summation.
- deduces the result type from the callable's return type.

### known limitations

- summation bounds are restricted to int.
- the callable must accept an integer argument.
- the result type must support initialization from zero and compound addition.
- intermediate and final sums may overflow or underflow.
- sequential floating-point summation may accumulate rounding errors.
- compensated summation is not implemented.
- large summation intervals may require significant computation time.
- an upper bound equal to the maximum representable int may cause loop-counter overflow.
- exceptions raised by the callable are propagated to the caller.

### complexity

- time: O(n), assuming constant-time callable evaluation and addition
- auxiliary space: O(1), excluding callable storage and internal allocations

n represents the number of terms in the summation.

## pi()

### supported behaviour

- evaluates a finite mathematical product.
- supports callable objects, lambda expressions, and compatible function pointers.
- includes both lower and upper integer bounds.
- returns one for an empty product.
- deduces the result type from the callable's return type.

### known limitations

- product bounds are restricted to int.
- the callable must accept an integer argument.
- the result type must support initialization from one and compound multiplication.
- intermediate and final products may overflow or underflow.
- sequential floating-point multiplication may accumulate rounding errors.
- large product intervals may require significant computation time.
- an upper bound equal to the maximum representable int may cause loop-counter overflow.
- exceptions raised by the callable are propagated to the caller.

### complexity

- time: O(n), assuming constant-time callable evaluation and multiplication
- auxiliary space: O(1), excluding callable storage and internal allocations

n represents the number of terms in the product.

## testing coverage

- implemented functions: 12/12
- passing tests: 68/68
- initial numerical testing completed.
- selected return type and exception testing completed.
- selected mathematical identity testing completed.

## pending improvements

- [ ] integrate `mathlib::common_numeric_type_t`
- [x] enforce numeric type restrictions for scalar operands
- [ ] implement consistent mixed signedness handling
- [ ] implement overflow and underflow detection
- [ ] resolve minimum signed integer edge cases
- [ ] improve floating-point remainder calculation
- [ ] standardize NaN and infinity handling
- [ ] standardize signed-zero handling
- [ ] implement compensated summation
- [ ] prevent summation and product loop-counter overflow
- [ ] expand numerical boundary testing
- [ ] perform sanitizer testing
- [ ] benchmark numerical accuracy and performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)