# Technical Analysis

## Candidate 3 — entry-length validation

### Confirmed source behavior at the supplied revision

- `src/reflection.cpp` — both public reflection verifier entry points construct a `Verifier` and then retrieve the root object.
- `include/flatbuffers/buffer.h` — `GetMutableRoot` returns null for a null pointer before dereferencing, but reads a `uoffset_t` without knowing the caller's supplied length.
- `include/flatbuffers/buffer.h` — the size-prefixed root helpers advance the pointer by `sizeof(SizeT)` before the lower-level root helper's null check.
- `include/flatbuffers/reflection.h` — `GetAnyRoot` and `GetAnySizePrefixedRoot` forward to those helpers.

Line numbers can drift; confirm them against the exact reference commit when preparing an upstream report.

## Ordinary verification path

The reported path is:

`Verify` → `GetAnyRoot(buf)` → `GetRoot` / `GetMutableRoot` → root-offset scalar read.

The generic root helper already checks null. The memory-safety issue is that it does not know the supplied length: a non-null buffer shorter than `sizeof(uoffset_t)` can be read as though it held a complete root offset.

## Size-prefixed verification path

The reported path is:

`VerifySizePrefixed` → `GetAnySizePrefixedRoot(buf)` → size-prefixed root helper → root-offset scalar read at `buf + sizeof(uoffset_t)`.

The size-prefixed helper performs pointer arithmetic before the lower-level null check. It also requires enough bytes for both the size prefix and root offset. The reflection verifier should validate `buf` and the minimum length before calling this helper.

## Proposed minimum sizes

- Ordinary buffer: at least `sizeof(uoffset_t)` bytes to read the root offset.
- Size-prefixed buffer: at least `2 * sizeof(uoffset_t)` bytes to hold the size prefix and root offset.

These checks address the described entry-point read. They do not replace the verifier's subsequent validation of the referenced table and its fields.

## Threat model Q1–Q6

| Question | Assessment |
|---|---|
| Q1 — Attacker | Untrusted sender able to supply truncated bytes to a verifier caller |
| Q2 — Victim | Application/service process performing validation |
| Q3 — Trust boundary | Untrusted request bytes → process memory |
| Q4 — Self-attack? | No, if attacker and validating service are distinct principals |
| Q5 — Feature abuse only? | No; the reported defect is an invalid memory read in parser code |
| Q6 — Payout eligibility | Not determined; program eligibility and reward decisions belong to Google |

## Reachability

Any caller that forwards attacker-controlled bytes and their length directly to `flatbuffers::Verify` or `flatbuffers::VerifySizePrefixed` may be affected. A concrete application-level input path is required to support claims of remote exploitation.

## Relationship to other verifier findings

Keep this candidate distinct from other reflection-verifier findings unless maintainers request a combined hardening change. If fixes are combined, document each root cause, test, and impact separately.
