# comparison function limitations

## implementation status

| function | status |
|---|---|
| `min()` | implemented |
| `max()` | implemented |
| `clamp()` | implemented |

implementation: 3/3 (100%)

## general limitations

- comparison functions currently support standard numeric types.
- boolean and non-numeric types are rejected through the core type system.
- numeric promotion uses `mathlib::common_numeric_type_t`.
- operands are converted to their promoted numeric type before comparison.
- unsupported mixed signedness combinations are rejected at compile time.
- integer-to-floating-point conversion may introduce precision loss.
- comparison results reflect promoted operand values rather than necessarily preserving the original mathematical values.
- arbitrary-precision and user-defined numeric types are not supported.
- custom comparison predicates are not supported.
- NaN handling is not standardized.
- signed-zero selection is dependent on operand order.
- comparison functions inherit relevant restrictions from the core type system.

see [type system limitations](../core/types.md) for additional details.

## min()

### supported behaviour

- returns the smaller of two numeric operands.
- supports operands of different numeric types.
- determines a common numeric type using the core promotion system.
- converts both operands to the common numeric type before comparison.
- returns the second promoted operand when both promoted operands compare equal.
- returns the result by value.

### known limitations

- accepts exactly two operands.
- variadic minimum evaluation is not implemented.
- container and iterator-based minimum evaluation is not implemented.
- custom comparison predicates are not supported.
- unsupported numeric type combinations cause compilation failure.
- conversion to a common floating-point type may cause distinct operands to compare equal.
- conversion may affect the ordering of sufficiently large integral and floating-point operands.
- equal operands select the second operand rather than the first operand.
- equal-operand selection differs from the conventional two-argument `std::min()` implementation.
- NaN comparisons are unordered.
- when either promoted operand is NaN, the comparison condition evaluates to false and the second promoted operand is returned.
- consequently, NaN handling is dependent on operand order.
- positive and negative zero compare equal, so the selected zero representation depends on the second operand.
- no explicit finite-value validation is performed.

### complexity

- time: O(1)
- auxiliary space: O(1)

## max()

### supported behaviour

- returns the larger of two numeric operands.
- supports operands of different numeric types.
- determines a common numeric type using the core promotion system.
- converts both operands to the common numeric type before comparison.
- returns the second promoted operand when both promoted operands compare equal.
- returns the result by value.

### known limitations

- accepts exactly two operands.
- variadic maximum evaluation is not implemented.
- container and iterator-based maximum evaluation is not implemented.
- custom comparison predicates are not supported.
- unsupported numeric type combinations cause compilation failure.
- conversion to a common floating-point type may cause distinct operands to compare equal.
- conversion may affect the ordering of sufficiently large integral and floating-point operands.
- equal operands select the second operand rather than the first operand.
- equal-operand selection differs from the conventional two-argument `std::max()` implementation.
- NaN comparisons are unordered.
- when either promoted operand is NaN, the comparison condition evaluates to false and the second promoted operand is returned.
- consequently, NaN handling is dependent on operand order.
- positive and negative zero compare equal, so the selected zero representation depends on the second operand.
- no explicit finite-value validation is performed.

### complexity

- time: O(1)
- auxiliary space: O(1)

## clamp()

### supported behaviour

- restricts a numeric input to a specified closed interval.
- supports different numeric types for the input, lower bound, and upper bound.
- returns the lower bound when the promoted input is below the promoted lower bound.
- returns the upper bound when the promoted input is above the promoted upper bound.
- returns the promoted input value when it lies within the promoted interval.
- accepts equal lower and upper bounds.
- rejects a promoted lower bound greater than the promoted upper bound with `std::invalid_argument`.
- performs bound validation after numeric conversion.
- evaluates the result through the composition of `min()` and `max()`.
- returns the result by value.

### known limitations

- inherits relevant limitations from `min()`, `max()`, and the core type system.
- common numeric type selection uses nested pairwise promotion.
- the lower and upper bound types are promoted before promotion with the input type.
- nested promotion may be order-dependent.
- unsupported intermediate promotions may cause compilation failure even when a suitable common floating-point type exists for all three operands.
- variadic numeric promotion is not implemented.
- conversion to a common floating-point type may alter the input or bounds.
- distinct bounds may become equal after conversion.
- bound validation is based on converted values rather than original values.
- invalid original bound ordering may become indistinguishable after precision loss.
- NaN bounds may bypass the lower-bound and upper-bound ordering validation.
- a NaN input with ordinary ordered non-NaN bounds currently produces the promoted lower-bound value.
- NaN bounds may produce results that do not satisfy the intended interval restriction.
- non-finite inputs and bounds are not explicitly rejected.
- signed-zero selection depends on operand order and the behaviour of dependent comparison functions.
- equal numeric values do not guarantee preservation of the original input representation.
- custom comparison predicates are not supported.

### complexity

- time: O(1)
- auxiliary space: O(1)

## testing coverage

| category | passing tests |
|---|---:|
| `min()` | 40 |
| `max()` | 40 |
| `clamp()` | 50 |
| total | 130 |

all 130 tests have passed on the current development environment.

### minimum and maximum testing

each function includes:

| category | checks |
|---|---:|
| basic integer comparisons | 10 |
| floating-point comparisons | 6 |
| mixed numeric type comparisons | 10 |
| numeric limit comparisons | 6 |
| return type verification | 6 |
| mathematical identities | 2 |
| total | 40 |

selected identity tests evaluate 40,401 integer operand pairs per identity.

### clamp testing

| category | checks |
|---|---:|
| basic integer cases | 12 |
| floating-point cases | 8 |
| mixed numeric type cases | 10 |
| numeric limit cases | 6 |
| invalid interval cases | 4 |
| return type verification | 6 |
| mathematical identities | 4 |
| total | 50 |

selected identity tests evaluate 86,961 valid integer input and bound combinations per identity.

### testing limitations

- standard library comparison functions are used as reference implementations in tests only.
- standard library comparison functions are not used by the mathematical implementations.
- passing tests do not establish correctness for every possible numeric type combination.
- NaN and signed-zero cases are intentionally excluded from the initial comparison test suite.
- precision loss during mixed integer and floating-point promotion requires additional testing.
- platform-dependent integer widths may affect supported promotion combinations.
- nested promotion failures require further compile-time verification.
- individual identity evaluations are not counted as separate top-level test cases.

## pending improvements

- [ ] implement variadic numeric promotion in the core type system
- [ ] eliminate order-dependent multi-type promotion
- [ ] improve mixed integer and floating-point precision preservation
- [ ] standardize equal-operand selection
- [ ] standardize NaN handling
- [ ] standardize infinity handling
- [ ] standardize signed-zero selection
- [ ] improve interval validation for non-finite bounds
- [ ] evaluate variadic minimum and maximum functions
- [ ] evaluate container-based comparison functions
- [ ] evaluate custom comparison predicates
- [ ] expand mixed numeric type boundary testing
- [ ] expand negative compilation testing
- [ ] expand floating-point precision testing
- [ ] verify standalone header compilation
- [ ] perform sanitizer testing
- [ ] perform cross-compiler testing
- [ ] perform cross-platform testing
- [ ] benchmark computational performance

## navigation

[return to arithmetic limitations](README.md)

[return to limitations index](../README.md)