#include "flatbuffers/flatbuffers.h"
#include "flatbuffers/reflection.h"
#include "flatbuffers/util.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

int main(int argc, char** argv) {
  if (argc != 3) {
    std::fprintf(stderr,
        "usage: %s schema.bfbs <verify-null|verify-short|verify-three|"
        "sizepref-null|sizepref-prefix-only>\n", argv[0]);
    return 2;
  }

  std::string schema_bytes;
  if (!flatbuffers::LoadFile(argv[1], true, &schema_bytes)) {
    std::fprintf(stderr, "failed to load schema\n");
    return 2;
  }

  flatbuffers::Verifier schema_verifier(
      reinterpret_cast<const uint8_t*>(schema_bytes.data()),
      schema_bytes.size());
  if (!reflection::VerifySchemaBuffer(schema_verifier)) {
    std::fprintf(stderr, "invalid reflection schema\n");
    return 2;
  }

  const auto* schema = reflection::GetSchema(schema_bytes.data());
  const auto* root = schema->root_table();
  const char* test = argv[2];

  if (std::strcmp(test, "verify-null") == 0) {
    std::printf("result=%d\n", static_cast<int>(
        flatbuffers::Verify(*schema, *root, nullptr, 0)));
    return 0;
  }

  if (std::strcmp(test, "verify-short") == 0) {
    const std::vector<uint8_t> input(1, 0);
    std::printf("result=%d\n", static_cast<int>(
        flatbuffers::Verify(*schema, *root, input.data(), input.size())));
    return 0;
  }

  if (std::strcmp(test, "verify-three") == 0) {
    const std::vector<uint8_t> input(3, 0);
    std::printf("result=%d\n", static_cast<int>(
        flatbuffers::Verify(*schema, *root, input.data(), input.size())));
    return 0;
  }

  if (std::strcmp(test, "sizepref-null") == 0) {
    std::printf("result=%d\n", static_cast<int>(
        flatbuffers::VerifySizePrefixed(*schema, *root, nullptr, 0)));
    return 0;
  }

  if (std::strcmp(test, "sizepref-prefix-only") == 0) {
    const std::vector<uint8_t> input(sizeof(flatbuffers::uoffset_t), 0);
    std::printf("result=%d\n", static_cast<int>(
        flatbuffers::VerifySizePrefixed(*schema, *root,
                                        input.data(), input.size())));
    return 0;
  }

  std::fprintf(stderr, "unknown test case: %s\n", test);
  return 2;
}
