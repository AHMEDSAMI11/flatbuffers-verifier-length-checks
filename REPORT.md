# Security Vulnerability Report

## Missing input-length validation in FlatBuffers reflection verifier entry points

| Field | Value |
|---|---|
| Project | `google/flatbuffers` |
| Reference commit | `0eece1ac88cc05b524632552654a9c007227f90b` |
| Component | C++ reflection runtime verifier |
| Entry points | `flatbuffers::Verify`, `flatbuffers::VerifySizePrefixed` |
| Relevant source | `src/reflection.cpp` |
| Reported sinks | `include/flatbuffers/buffer.h`, `include/flatbuffers/reflection.h` |
| CWE | CWE-125 — Out-of-bounds Read |
| Suggested severity | Medium; final rating depends on caller reachability and deployment context |

## 1. Summary

The supplied analysis identifies missing minimum-input-length validation in the reflection verifier entry points.

The ordinary verification path obtains the root object through `GetAnyRoot(buf)`. The helper has a null-pointer guard in the underlying `GetMutableRoot` implementation, but it does not know the caller-supplied length and reads a complete `uoffset_t` from the buffer. A non-null input shorter than `sizeof(uoffset_t)` can therefore trigger an out-of-bounds read.

The size-prefixed path obtains the root through `GetAnySizePrefixedRoot(buf)`. The underlying size-prefixed helper advances the pointer by one `uoffset_t` before reaching the lower-level root helper. The entry point must reject null and undersized inputs before that pointer arithmetic and before the root-offset read. A size-prefixed buffer must contain both the size-prefix field and the root-offset field.

## 2. Affected code paths

### Ordinary buffer

Reported path:

`flatbuffers::Verify` → `GetAnyRoot(buf)` → `GetRoot` / `GetMutableRoot` → `ReadScalar<uoffset_t>(buf)`

The root helper checks for null, but it cannot validate the caller's length. The verifier entry point must reject `length < sizeof(uoffset_t)` before retrieving the root.

### Size-prefixed buffer

Reported path:

`flatbuffers::VerifySizePrefixed` → `GetAnySizePrefixedRoot(buf)` → `GetSizePrefixedRoot` / `GetMutableSizePrefixedRoot` → root-offset read at `buf + sizeof(uoffset_t)`.

The size-prefixed helpers perform pointer arithmetic before the lower-level `GetMutableRoot` null guard can run. The entry point must reject null and any length smaller than two `uoffset_t` fields before calling the helper.

## 3. Attacker-controlled input

The attacker controls the byte sequence and its length when an application passes untrusted input to either verifier entry point.

Reported malformed cases:

- `Verify`: non-null lengths 0–3.
- `VerifySizePrefixed`: null/empty input and a 4-byte prefix-only input.

Application-level exploitability requires an actual untrusted-input path to the affected API.

## 4. Reproduction observations supplied for this candidate

The research notes report:

- Guard-page tests for `Verify` with lengths 0 and 1, producing SIGSEGV (exit 139).
- A size-prefixed test with a 4-byte prefix-only input, producing SIGSEGV (exit 139).
- An AddressSanitizer heap-buffer-overflow for a 1-byte heap allocation, reporting a 4-byte read.
- After the proposed fix, malformed inputs return false, while valid ordinary and size-prefixed buffers continue to verify.

These are **reported observations from the supplied notes**. They have not been independently executed in this repository. Attach raw logs, compiler version, OS, exact build commands, and commit hash before submission.

## 5. Root cause

The verifier entry points delegate to root-access helpers before enforcing minimum input length. Those helpers read a `uoffset_t` (4 bytes) from the input. The caller-provided length does not constrain a raw pointer read unless the verifier entry point validates it first.

For the ordinary path, null is already handled by the generic root helper; the missing check is the length of a non-null input. For the size-prefixed path, the entry point must also reject null before helper-level pointer arithmetic.

## 6. Remediation

At each public entry point:

1. Reject a null input pointer before any pointer arithmetic or dereference.
2. For ordinary buffers, reject `length < sizeof(uoffset_t)`.
3. For size-prefixed buffers, reject lengths smaller than `2 * sizeof(uoffset_t)` before obtaining the size-prefixed root.
4. Add regression tests for null, zero-length, truncated, prefix-only, and valid inputs.
5. Preserve existing behavior for valid inputs.

A proposed diff is included at [PATCH/verifier-entry-length-checks.patch](PATCH/verifier-entry-length-checks.patch). The generic size-prefixed helper APIs are not modified by that entry-point patch.

## 7. Validation criteria

A proposed fix should be accepted only when:

- Malformed cases return false without sanitizer findings or process crashes.
- Null-pointer cases are handled safely.
- Valid ordinary and size-prefixed buffers still verify successfully.
- The complete upstream test suite passes.
- ASan and, where available, UBSan builds pass.

## 8. Limitations

Remote reachability is conditional. A remote attacker must be able to cause an application to pass a truncated attacker-controlled buffer and its corresponding length to the affected API. A library-level PoC alone does not prove that a specific deployed service is remotely exploitable.

See [IMPACT.md](IMPACT.md) for impact only.
