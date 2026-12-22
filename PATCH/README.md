# Patch status: implementation not yet attached

The supplied candidate description does not include an actual patch diff. No patch is fabricated here.

## Required changes

1. In `Verify`, reject null input and lengths smaller than the ordinary root-offset field before calling `GetAnyRoot`.
2. In `VerifySizePrefixed`, reject null input and lengths too short to contain the size prefix and root offset before calling `GetAnySizePrefixedRoot`.
3. Reorder null checks in size-prefixed root helpers so pointer arithmetic never occurs on a null pointer.
4. Add regression tests for null, zero-length, truncated, prefix-only, and valid inputs.

## Before implementing

Check out the reference revision:

```bash
git checkout 0eece1ac88cc05b524632552654a9c007227f90b
```

Confirm signatures, helper behavior, serialized layout, and minimum required sizes. Implement checks consistent with project conventions and run the regression plan. Do not guess constants from line numbers alone.
