# Evidence Checklist

This records observations from the supplied research notes. It is **not** proof that tests were executed in this repository.

## Reported vulnerable-build observations

- `Verify` with guard-page lengths 0 and 1: SIGSEGV, exit 139.
- `VerifySizePrefixed` with length 4: SIGSEGV, exit 139.
- ASan 1-byte heap allocation: heap-buffer-overflow, READ of size 4.

## Reported patched-build observations

- Malformed ordinary buffers return false.
- Malformed size-prefixed buffers return false.
- Valid ordinary and size-prefixed buffers return true.
- Null-pointer cases return safely.

## Attach before submission

- [ ] Exact commit hash and `git status`
- [ ] OS and architecture
- [ ] Compiler and version
- [ ] CMake build logs
- [ ] ASan output from vulnerable revision
- [ ] ASan output from patched revision
- [ ] Valid-buffer regression output
- [ ] Actual patch diff
- [ ] Full test-suite result
