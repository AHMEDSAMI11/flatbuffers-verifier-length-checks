#include "flatbuffers/flatbuffers.h"
#include "flatbuffers/reflection.h"
#include "flatbuffers/util.h"

#include <cstdint>
#include <cstdio>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) {
    std::fprintf(stderr, "usage: %s schema.bfbs\\n", argv[0]);
    return 2;
  }

  std::string schema_bytes;
  if (!flatbuffers::LoadFile(argv[1], true, &schema_bytes)) {
    std::fprintf(stderr, "failed to load schema\\n");
    return 2;
  }

  flatbuffers::Verifier schema_verifier(
      reinterpret_cast<const uint8_t*>(schema_bytes.data()),
      schema_bytes.size());
  if (!reflection::VerifySchemaBuffer(schema_verifier)) {
    std::fprintf(stderr, "invalid reflection schema\\n");
    return 2;
  }

  const auto* schema = reflection::GetSchema(schema_bytes.data());
  const auto* root = schema->root_table();

  const uint8_t one_byte[] = {0x00};
  const uint8_t three_bytes[] = {0x00, 0x00, 0x00};
  const uint8_t size_prefix_only[] = {0x00, 0x00, 0x00, 0x00};

  std::printf("Verify length=1: %d\\n",
      static_cast<int>(flatbuffers::Verify(
          *schema, *root, one_byte, sizeof(one_byte))));
  std::printf("Verify length=3: %d\\n",
      static_cast<int>(flatbuffers::Verify(
          *schema, *root, three_bytes, sizeof(three_bytes))));
  std::printf("VerifySizePrefixed length=4: %d\\n",
      static_cast<int>(flatbuffers::VerifySizePrefixed(
          *schema, *root, size_prefix_only, sizeof(size_prefix_only))));

  std::printf("Verify null length=0: %d\\n",
      static_cast<int>(flatbuffers::Verify(
          *schema, *root, nullptr, 0)));
  std::printf("VerifySizePrefixed null length=0: %d\\n",
      static_cast<int>(flatbuffers::VerifySizePrefixed(
          *schema, *root, nullptr, 0)));
  return 0;
}
