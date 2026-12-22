# Regression Test Plan

Run against both the vulnerable reference revision and the patched revision.

| Case | API | Input | Reported vulnerable observation | Expected fixed behavior |
|---|---|---|---|---|
| T1 | `Verify` | null, length 0 | invalid read/crash reported | returns false safely |
| T2 | `Verify` | non-null, length 0 | invalid read/crash reported | returns false safely |
| T3 | `Verify` | non-null, length 1 | ASan 4-byte read reported | returns false safely |
| T4 | `Verify` | non-null, length 3 | incomplete root offset | returns false safely |
| T5 | `VerifySizePrefixed` | null, length 0 | null-adjacent access reported | returns false safely |
| T6 | `VerifySizePrefixed` | non-null, length 4 | prefix-only input; root read reported | returns false safely |
| T7 | `Verify` | valid ordinary buffer | acceptance must be preserved | returns true |
| T8 | `VerifySizePrefixed` | valid size-prefixed buffer | acceptance must be preserved | returns true |

## Requirements

- Execute malformed cases separately if the vulnerable build crashes.
- Use ASan and retain complete stack traces.
- Use guard-page tests only as additional evidence.
- Verify valid inputs to avoid over-restrictive checks.
- Run the complete upstream suite.
- Do not mark tests passed until actual output is captured.
