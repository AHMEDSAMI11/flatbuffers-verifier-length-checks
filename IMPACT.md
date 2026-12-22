# Security Impact

An attacker who can cause an application to pass a truncated, attacker-controlled FlatBuffer to the affected reflection verifier entry point may trigger an out-of-bounds read.

The reported read is a 4-byte `uoffset_t` access even when the supplied input does not contain the required number of bytes. Depending on memory layout, this invalid access may terminate the validating process.

## Demonstrated / reported impact

- **Out-of-bounds read:** A 4-byte scalar read is reported beyond the supplied input boundary.
- **Process crash:** Guard-page reproductions are reported to terminate with SIGSEGV (exit status 139).
- **Denial of service:** If an exposed application processes attacker-controlled truncated buffers through the affected API, triggering the condition may disrupt the service.

## Preconditions for application-level impact

- The application calls `flatbuffers::Verify` or `flatbuffers::VerifySizePrefixed`.
- The input bytes and length are attacker-influenced.
- The application does not reject truncated input before invoking the verifier.
- The crash occurs in a process whose availability matters to the application or service.

## Impact not demonstrated

- Arbitrary code execution.
- Arbitrary memory modification.
- Sensitive information disclosure.
- Privilege escalation.

**Overall impact:** Potential denial of service caused by an out-of-bounds read (CWE-125). Remote exploitability depends on the reachability of the affected API from an untrusted input channel.
