# Contributing

Bug reports and focused corrections are welcome. Preserve the public API contract unless a reproducible correctness defect requires a reviewed change.

Before submitting a change:

1. Add or update a deterministic test that reproduces the behavior.
2. Configure C99 tests with strict warnings enabled.
3. Run the full CTest suite in Debug and Release.
4. Include any required test inputs, seeds, compiler version, and expected results in the change description.

Keep production code allocation-free and independent of operating-system services and optional libraries. Do not weaken an existing test to accommodate a changed implementation.
