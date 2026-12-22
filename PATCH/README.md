# Proposed Patch

The proposed source diff is in [verifier-entry-length-checks.patch](verifier-entry-length-checks.patch).

## Changes

1. `Verify` rejects a null pointer and input lengths smaller than one `uoffset_t` before calling `GetAnyRoot`.
2. `VerifySizePrefixed` rejects a null pointer and input lengths smaller than two `uoffset_t` fields (size prefix + root offset) before calling `GetAnySizePrefixedRoot`.

## Important scope note

This patch hardens the two reflection-verifier entry points described in Candidate 3. It does not change the generic `GetMutableSizePrefixedRoot` / `GetSizePrefixedRoot` helpers for callers outside these entry points.

## Validation status

**Not yet compiled or tested.** Before submission:

- Apply the patch to the exact reference commit.
- Run the regression plan in `../tests/REGRESSION_TEST_PLAN.md`.
- Run the full upstream test suite and sanitizer builds.
- Confirm valid regular and size-prefixed buffers still pass.
- Capture actual command output in `../evidence/`.

Do not describe this patch as verified until those checks pass.
