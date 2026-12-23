# type system limitations

## implementation status

| utility | status |
|---|---|
| `is_numeric_v` | implemented |
| `is_mixed_signedness_v` | implemented |
| `common_numeric_type` | implemented |
| `common_numeric_type_t` | implemented |

## supported behaviour

- compile-time numeric type detection.
- detection of mixed signedness between integral types.
- automatic numeric type promotion.
- range-based selection of signed integer types.
- rejection of unsupported numeric combinations at compile time.
- support for standard integral and floating-point types, excluding bool from numeric promotion.

## is_numeric_v

### known limitations

- boolean types are intentionally excluded.
- references, pointers, enumerations, and user-defined numeric types are not supported.
- arbitrary-precision integers and custom floating-point types are not supported.
- numeric classification does not validate individual runtime values.

## is_mixed_signedness_v

### known limitations

- only detects mixed signedness between integral types.
- floating-point operands always produce a false result.
- bool may be classified as an unsigned integral type by the underlying standard library traits.
- detection of mixed signedness does not guarantee that a suitable common signed type exists.

## common_numeric_type_t

### known limitations

- currently accepts exactly two template arguments.
- nested promotion of three or more types may be order-dependent.
- unsupported intermediate promotions may cause compilation failure even when a suitable final floating-point type exists.
- boolean and non-arithmetic types are rejected at compile time.
- mixed signed and unsigned integer types are rejected when no supported signed type can represent both input ranges.
- signed integer promotion selects the first suitable type from int, long, and long long.
- resulting types may differ between platforms due to differences in integer widths.
- mixed signedness promotion may select a different signed type of equal representable range.
- promotion follows a c#-inspired policy rather than an exact reproduction of c# numeric conversion rules.
- floating-point promotion follows standard c++ common-type rules.
- integer-to-floating-point conversions may lose precision.
- promotion does not prevent arithmetic overflow, underflow, or division by zero.
- invalid non-numeric combinations may produce additional compiler diagnostics beyond the intended static assertion.

## computational complexity

- runtime type-selection overhead: none
- runtime auxiliary storage for type selection: none

all type-selection operations are performed at compile time.

## testing coverage

| category | checks |
|---|---:|
| numeric type detection | 20 |
| mixed signedness detection | 17 |
| identical types | 7 |
| same signedness promotion | 4 |
| floating-point promotion | 9 |
| mixed signedness promotion | 13 |
| value preservation | 7 |
| cv-qualified types | 3 |
| negative compilation checks | 3 |
| total | 83 |

all 83 checks passed on the current development environment.

## pending improvements

- [ ] variadic numeric promotion
- [ ] order-independent multi-type promotion
- [ ] improved compile-time diagnostics
- [ ] consistent boolean exclusion across numeric traits
- [ ] integration into existing mathematical functions
- [ ] exhaustive numeric type combination testing
- [ ] floating-point conversion precision testing
- [ ] cross-platform integer width verification
- [ ] cross-compiler compatibility testing

## navigation

[return to core limitations](README.md)

[return to limitations index](../README.md)