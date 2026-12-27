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
- variadic detection of mixed signedness across integral types.
- single-type and variadic global numeric type promotion.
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

- accepts a type pack; true only when all types are integral and at least one signed and one unsigned type are present.
- empty packs, single-type packs, same-signedness packs, and packs containing a floating-point or other non-integral type produce false.
- bool may be classified as an unsigned integral type by the underlying standard library traits.
- detection of mixed signedness does not guarantee that a suitable common signed type exists.

## common_numeric_type_t

### known limitations

- accepts one or more template arguments; an empty common-type request is unsupported.
- determines a global promoted type across the original pack. callers should pass every operand type directly instead of manually nesting promotions.
- all-integral mixed-signedness packs choose a signed type based on the maximum input range; a pack containing floating-point types instead follows standard c++ common-type rules.
- boolean and non-arithmetic types are rejected at compile time.
- mixed signed and unsigned integer packs are rejected when no supported signed type can represent all input ranges.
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
- mixed integral range detection examines the type pack at compile time; no runtime iteration or recursive dispatch is needed.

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
| variadic mixed signedness detection | 12 |
| single-type promotion | 3 |
| variadic same signedness promotion | 5 |
| variadic floating-point promotion | 12 |
| variadic mixed signedness promotion | 15 |
| variadic value preservation | 5 |
| negative compilation checks | 8 |
| **total** | **140** |

all 132 positive static assertions and 8 independently registered expected compilation failures passed. the additional negative cases reject unsupported variadic integral ranges, bool or a non-numeric type within a pack, and invalid single-type promotions.

## pending improvements

- [x] variadic numeric promotion
- [x] global multi-type promotion with permutation coverage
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