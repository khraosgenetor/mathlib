# limitations

this directory documents the known limitations, implementation restrictions, numerical precision concerns, and pending improvements of mathlib.

## general limitations

- mathlib is currently under active development.
- implementation completeness does not guarantee numerical correctness across all possible inputs.
- arithmetic overflow and underflow are not universally detected.
- floating-point operations are subject to rounding, cancellation, and precision loss.
- handling of NaN, infinity, and signed zero is not yet standardized across all modules.
- numeric promotion is not yet integrated into every mathematical function.
- the current dense univariate real-polynomial submodule is implemented. automatic promotion is supported for division, integration and selected derived operations, but cross-type polynomial arithmetic, complex roots, Laurent polynomials, and arbitrary precision remain pending.
- floating-point polynomial multiplication now uses ordinary convolution to avoid Karatsuba-specific cancellation. signed overflow, unsigned wrapping, and general floating-point rounding remain possible.
- floating-point polynomial long division uses a relative leading-coefficient cancellation check; it may still fail on poorly scaled inputs or lose accuracy in other coefficients.
- higher-degree real roots are numerical approximations; closely spaced roots and inferred multiplicities may be inaccurate. the Cauchy bound or intermediate evaluation can exceed the available floating-point range even when some roots are representable.
- exhaustive boundary testing, additional sanitizer testing, and cross-platform verification remain pending; selected GCC sanitizer checks passed on an earlier arithmetic version and have not been repeated on the expanded repository suite.
- performance and numerical stability are not yet fully benchmarked.

## verification status

| category | passing checks | failed checks |
|---|---:|---:|
| arithmetic runtime | 995 | 0 |
| algebra ordinary runtime | 579,420 | 0 |
| core compile-time | 132 | 0 |
| core expected compilation failures | 8 | 0 |
| **ordinary counted total** | **580,555** | **0** |
| additional algebra stress checks | 53 | 0 |
| **extended counted total** | **580,608** | **0** |

all 11 ctest targets passed in 1.17 seconds on the development build. the complete optional algebra stress run passed 579,473 checks (ordinary plus 53 additional). both previously reproduced polynomial stress regressions now pass. the 14 standalone algebra API static assertions are also compiled, but are not included in the runtime/core totals above.

passing the suite is not proof of universal numerical correctness. see [polynomial limitations](algebra/polynomials.md), [comparison limitations](arithmetic/comparison.md), and [type system limitations](core/types.md) for remaining restrictions.

## module index

| module | limitations |
|---|---|
| core | [view](core/README.md) |
| arithmetic | [view](arithmetic/README.md) |
| algebra | [view](algebra/README.md) |
| trigonometry | [view](trigonometry/README.md) |
| geometry | [view](geometry/README.md) |
| calculus | [view](calculus/README.md) |
| differential equations | [view](calculus/differential_equations/README.md) |
| number theory | [view](number_theory/README.md) |
| discrete mathematics | [view](discrete/README.md) |
| combinatorics | [view](discrete/combinatorics/README.md) |
| probability | [view](probability/README.md) |
| distributions | [view](probability/distributions/README.md) |
| statistics | [view](statistics/README.md) |
| analysis | [view](analysis/README.md) |
| numerical methods | [view](numerical/README.md) |
| optimization | [view](optimization/README.md) |
| transforms | [view](transforms/README.md) |
| special functions | [view](special_functions/README.md) |
| topology | [view](topology/README.md) |

## documentation conventions

each module contains an index of its submodules and module-wide limitations.

each implemented submodule documents:

- supported behaviour
- known limitations
- domain restrictions
- numerical precision
- type and range restrictions
- computational complexity
- testing coverage
- pending improvements

empty or incomplete limitation documents do not imply that the corresponding module has no limitations.

## reporting limitations

undocumented limitations, unexpected behaviour, numerical inaccuracies, and implementation defects may be reported through the repository's issue tracker.

## navigation

[return to project readme](../README.md)