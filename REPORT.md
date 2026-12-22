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

The supplied analysis identifies missing minimum-length and null-pointer validation in the reflection verifier entry points.

The ordinary verification path reportedly obtains a root pointer through `GetAnyRoot(buf)` without first proving that the input pointer is non-null and that the supplied length contains a complete root-offset field. The size-prefixed path reportedly obtains a size-prefixed root without establishing that the input contains the required prefix and root-offset bytes.

The reported consequence is a 4-byte scalar read from an input that may be shorter than the required data. For size-prefixed input, the root-offset read is reported at `buf + sizeof(uoffset_t)`. Exact call paths and line numbers must be checked against the target commit before submission.

## 2. Affected code paths

### Ordinary buffer

Reported path:

`flatbuffers::Verify` → `GetAnyRoot(buf)` → `GetMutableRoot` → `ReadScalar<uoffset_t>(buf)`

The entry point should reject a null pointer and any length smaller than `sizeof(uoffset_t)` before reading the root offset.

### Size-prefixed buffer

Reported path:

`flatbuffers::VerifySizePrefixed` → `GetAnySizePrefixedRoot(buf)` → size-prefixed root helper → scalar read at the root-offset location.

The entry point should establish that the buffer includes the complete size prefix and root offset before accessing either field. The supplied notes further report pointer arithmetic before a null check in `GetMutableSizePrefixedRoot`; inspect the helper in the target revision and ensure validation precedes pointer arithmetic.

## 3. Attacker-controlled input

The attacker controls the byte sequence and its length when an application passes untrusted input to either verifier entry point.

Reported malformed cases:

- `Verify`: lengths 0–3.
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

The verifier entry points reportedly delegate to root-access helpers before enforcing the minimum input size. Those helpers read a `uoffset_t` (4 bytes) from the input. The caller-provided length does not constrain a raw pointer read unless the entry point validates the pointer and length first.

## 6. Remediation

At each public entry point:

1. Reject a null input pointer before pointer arithmetic or dereference.
2. For ordinary buffers, reject `length < sizeof(uoffset_t)`.
3. For size-prefixed buffers, reject lengths too small to contain the full required prefix and root-offset representation.
4. Ensure size-prefixed helpers do not perform pointer arithmetic on null pointers before checking them.
5. Add regression tests for all truncated lengths and valid minimal buffers.
6. Preserve existing behavior for valid inputs.

Confirm the exact required byte count from the target source definitions and serialized format before implementing the check; do not guess constants.

## 7. Validation criteria

A proposed fix should be accepted only when:

- Malformed cases return false without sanitizer findings or process crashes.
- Null-pointer cases are handled according to the public API contract.
- Valid ordinary and size-prefixed buffers still verify successfully.
- The complete upstream test suite passes.
- ASan and, where available, UBSan builds pass.

## 8. Limitations

Remote reachability is conditional. A remote attacker must be able to cause an application to pass a truncated attacker-controlled buffer and its corresponding length to the affected API. A library-level PoC alone does not prove that a specific deployed service is remotely exploitable.

See [IMPACT.md](IMPACT.md) for impact only.
