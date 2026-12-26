# limitations

this directory documents the known limitations, implementation restrictions, numerical precision concerns, and pending improvements of mathlib.

## general limitations

- mathlib is currently under active development.
- implementation completeness does not guarantee numerical correctness across all possible inputs.
- arithmetic overflow and underflow are not universally detected.
- floating-point operations are subject to rounding, cancellation, and precision loss.
- handling of NaN, infinity, and signed zero is not yet standardized across all modules.
- numeric promotion is not yet integrated into every mathematical function.
- the polynomial submodule is partially implemented; mixed coefficient types, fractional integral division, and floating-point numerical stability remain unresolved.
- exhaustive boundary testing, additional sanitizer testing, and cross-platform verification remain pending; selected GCC sanitizer checks have been completed for arithmetic.
- performance and numerical stability are not yet fully benchmarked.

the ordinary algebra test suite passes, but optional numerical-stability stress cases are tracked separately. see [polynomial limitations](algebra/polynomials.md) for the known Karatsuba and long division issues.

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