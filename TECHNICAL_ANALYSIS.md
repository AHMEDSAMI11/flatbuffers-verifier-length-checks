# Technical Analysis

## Candidate 3 — entry-length validation

### Reported source locations

- `src/reflection.cpp:786-791` — ordinary `Verify` entry point.
- `src/reflection.cpp:794-800` — `VerifySizePrefixed` entry point.
- `include/flatbuffers/buffer.h:205` and `:215` — root helper reads.
- `include/flatbuffers/reflection.h:99` — reported reflection helper/call path.

**Line numbers are from the supplied candidate notes and may drift. Confirm them against the exact reference commit before citing them upstream.**

## Ordinary verification path

The reported issue is that `Verify` calls `GetAnyRoot(buf)` without first validating:

- `buf != nullptr`
- `length >= sizeof(uoffset_t)`

The root helper then reads the root offset. A 0–3 byte input cannot contain a complete 4-byte `uoffset_t`.

## Size-prefixed verification path

The reported issue is that `VerifySizePrefixed` calls `GetAnySizePrefixedRoot(buf)` without checking that the supplied length covers the size prefix and root offset. The notes further identify pointer arithmetic before a null check in `GetMutableSizePrefixedRoot`.

Inspect the actual helper implementation and exact required byte count in the target revision. The fix must validate before pointer arithmetic and scalar reads.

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
