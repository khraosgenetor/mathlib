# core limitations

the core module provides foundational utilities used by mathematical modules throughout mathlib.

## implementation status

| submodule | status | limitations |
|---|---|---|
| types | implemented | [view](types.md) |

## testing status

- positive compile-time checks: 80/80 passed
- negative compilation checks: 3/3 passed
- total verified checks: 83/83

## general limitations

- core utilities are currently designed around c++17.
- numeric promotion is not yet integrated into all mathematical modules.
- successful type promotion does not guarantee that subsequent arithmetic operations are free from overflow or underflow.
- cross-platform and cross-compiler compatibility requires further verification.
- core utilities are excluded from the mathematical function implementation tracker.

## navigation

[return to limitations index](../README.md)