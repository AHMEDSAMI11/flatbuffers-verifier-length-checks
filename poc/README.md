# Local PoC

Use only a local, disposable checkout/build of the affected FlatBuffers revision. This reproducer calls the public reflection verifier with truncated buffers. It is intended for local debugging and regression validation, not for testing production services.

## Build

Check out the reference revision and build with AddressSanitizer:

```bash
git checkout 0eece1ac88cc05b524632552654a9c007227f90b

cmake -S . -B build-asan \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-O1 -g -fsanitize=address -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address"

cmake --build build-asan -j"$(nproc)"
```

The harness expects a valid binary reflection schema (`.bfbs`) that can be loaded by the reflection API. Supply its path as the first argument.

## Compile

Link `poc/verify_truncated.cpp` against the FlatBuffers library produced by your build. Exact target/library paths may vary by project version.

## Run

```bash
./verify_truncated root.bfbs
```

The harness exercises null/short ordinary buffers and a size-prefixed prefix-only input. The vulnerable build may abort under ASan. A corrected build should reject malformed input safely.

Record the exact compiler, build configuration, commit, command, and raw output in `evidence/`. Do not label a test as passed until the output has actually been captured.
