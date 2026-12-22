# FlatBuffers Reflection Verifier — Input-Length Validation Research

**Candidate:** 3 — missing entry-length checks in reflection verifier entry points  
**Target:** [google/flatbuffers](https://github.com/google/flatbuffers)  
**Reference commit supplied:** `0eece1ac88cc05b524632552654a9c007227f90b`  
**Classification:** CWE-125 — Out-of-bounds Read  
**Repository status:** Research workspace

## Contents

- [REPORT.md](REPORT.md) — vulnerability report
- [IMPACT.md](IMPACT.md) — impact only
- [TECHNICAL_ANALYSIS.md](TECHNICAL_ANALYSIS.md) — root cause and threat model
- [poc/](poc/) — local C++ reproducer
- [tests/REGRESSION_TEST_PLAN.md](tests/REGRESSION_TEST_PLAN.md) — malformed and valid-input test matrix
- [PATCH/](PATCH/) — proposed patch diff and validation status
- [evidence/EXPECTED_RESULTS.md](evidence/EXPECTED_RESULTS.md) — evidence checklist
- [DISCLOSURE.md](DISCLOSURE.md) — responsible disclosure notes

## Patch status

A proposed entry-point bounds-check patch is included at [PATCH/verifier-entry-length-checks.patch](PATCH/verifier-entry-length-checks.patch). It has **not** yet been compiled or tested against the target checkout.

## Safety and disclosure

Keep the repository private while the issue is untriaged. Submit security findings through the project's designated security reporting channel. Do not publish exploit details before coordinated disclosure.
