// src: RTTI class hierarchies and scalar deleting destructors of the listed classes (client/server/host game modules).
// Each instance below derives from its RTTI base chain; member layout past the nearest base with a known size is not
// recovered, so the bytes between are typed unk<offset> members checked by static_assert against the shipped delete size.
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);

// src: RTTI ConCommandBase
class ConCommandBase {
public:
  virtual ~ConCommandBase() {}
  ConCommandBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
};

// src: RTTI ConCommandBase, scalar deleting destructor FUN_2a2940
ConCommandBase::ConCommandBase() {}
static_assert(sizeof(ConCommandBase) == 48, "ConCommandBase size");
static_assert(offsetof(ConCommandBase, unk08) == 8, "ConCommandBase::unk08");
static_assert(offsetof(ConCommandBase, unk10) == 16, "ConCommandBase::unk10");
static_assert(offsetof(ConCommandBase, unk18) == 24, "ConCommandBase::unk18");
static_assert(offsetof(ConCommandBase, unk20) == 32, "ConCommandBase::unk20");
static_assert(offsetof(ConCommandBase, unk28) == 40, "ConCommandBase::unk28");
