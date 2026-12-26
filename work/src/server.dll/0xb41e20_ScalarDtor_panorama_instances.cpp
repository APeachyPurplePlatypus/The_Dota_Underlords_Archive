// src: RTTI class hierarchies and scalar deleting destructors of the listed classes (client/server/host game modules).
// Each instance below derives from its RTTI base chain; member layout past the nearest base with a known size is not
// recovered, so the bytes between are typed unk<offset> members checked by static_assert against the shipped delete size.
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);

// src: RTTI CCoJob
class CCoJob {
public:
  virtual ~CCoJob();
};
// src: RTTI GCSDK::CJob
namespace GCSDK {
class CJob : public CCoJob {
public:
  virtual ~CJob() {}
  CJob();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
  uint64_t unk40;
  uint64_t unk48;
  uint64_t unk50;
  uint64_t unk58;
  uint64_t unk60;
  uint64_t unk68;
  uint64_t unk70;
  uint64_t unk78;
  uint64_t unk80;
  uint64_t unk88;
  uint64_t unk90;
  uint64_t unk98;
  uint64_t unka0;
  uint64_t unka8;
  uint64_t unkb0;
  uint64_t unkb8;
  uint64_t unkc0;
  uint64_t unkc8;
  uint64_t unkd0;
  uint64_t unkd8;
  uint64_t unke0;
  uint64_t unke8;
  uint64_t unkf0;
  uint64_t unkf8;
  uint64_t unk100;
  uint64_t unk108;
  uint64_t unk110;
  uint64_t unk118;
  uint64_t unk120;
  uint64_t unk128;
};
}
// src: RTTI GCSDK::CSharedObjectTypeCache
namespace GCSDK {
class CSharedObjectTypeCache {
public:
  virtual ~CSharedObjectTypeCache();
};
}
// src: RTTI GCSDK::CGCClientSharedObjectTypeCache
namespace GCSDK {
class CGCClientSharedObjectTypeCache : public GCSDK::CSharedObjectTypeCache {
public:
  virtual ~CGCClientSharedObjectTypeCache() {}
  CGCClientSharedObjectTypeCache();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
};
}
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

// src: RTTI GCSDK::CJob, scalar deleting destructor FUN_b41e20
GCSDK::CJob::CJob() {}
static_assert(sizeof(GCSDK::CJob) == 304, "GCSDK::CJob size");
static_assert(offsetof(GCSDK::CJob, unk08) == 8, "GCSDK::CJob::unk08");
static_assert(offsetof(GCSDK::CJob, unk10) == 16, "GCSDK::CJob::unk10");
static_assert(offsetof(GCSDK::CJob, unk18) == 24, "GCSDK::CJob::unk18");
static_assert(offsetof(GCSDK::CJob, unk20) == 32, "GCSDK::CJob::unk20");
static_assert(offsetof(GCSDK::CJob, unk28) == 40, "GCSDK::CJob::unk28");
static_assert(offsetof(GCSDK::CJob, unk30) == 48, "GCSDK::CJob::unk30");
static_assert(offsetof(GCSDK::CJob, unk38) == 56, "GCSDK::CJob::unk38");
static_assert(offsetof(GCSDK::CJob, unk40) == 64, "GCSDK::CJob::unk40");
static_assert(offsetof(GCSDK::CJob, unk48) == 72, "GCSDK::CJob::unk48");
static_assert(offsetof(GCSDK::CJob, unk50) == 80, "GCSDK::CJob::unk50");
static_assert(offsetof(GCSDK::CJob, unk58) == 88, "GCSDK::CJob::unk58");
static_assert(offsetof(GCSDK::CJob, unk60) == 96, "GCSDK::CJob::unk60");
static_assert(offsetof(GCSDK::CJob, unk68) == 104, "GCSDK::CJob::unk68");
static_assert(offsetof(GCSDK::CJob, unk70) == 112, "GCSDK::CJob::unk70");
static_assert(offsetof(GCSDK::CJob, unk78) == 120, "GCSDK::CJob::unk78");
static_assert(offsetof(GCSDK::CJob, unk80) == 128, "GCSDK::CJob::unk80");
static_assert(offsetof(GCSDK::CJob, unk88) == 136, "GCSDK::CJob::unk88");
static_assert(offsetof(GCSDK::CJob, unk90) == 144, "GCSDK::CJob::unk90");
static_assert(offsetof(GCSDK::CJob, unk98) == 152, "GCSDK::CJob::unk98");
static_assert(offsetof(GCSDK::CJob, unka0) == 160, "GCSDK::CJob::unka0");
static_assert(offsetof(GCSDK::CJob, unka8) == 168, "GCSDK::CJob::unka8");
static_assert(offsetof(GCSDK::CJob, unkb0) == 176, "GCSDK::CJob::unkb0");
static_assert(offsetof(GCSDK::CJob, unkb8) == 184, "GCSDK::CJob::unkb8");
static_assert(offsetof(GCSDK::CJob, unkc0) == 192, "GCSDK::CJob::unkc0");
static_assert(offsetof(GCSDK::CJob, unkc8) == 200, "GCSDK::CJob::unkc8");
static_assert(offsetof(GCSDK::CJob, unkd0) == 208, "GCSDK::CJob::unkd0");
static_assert(offsetof(GCSDK::CJob, unkd8) == 216, "GCSDK::CJob::unkd8");
static_assert(offsetof(GCSDK::CJob, unke0) == 224, "GCSDK::CJob::unke0");
static_assert(offsetof(GCSDK::CJob, unke8) == 232, "GCSDK::CJob::unke8");
static_assert(offsetof(GCSDK::CJob, unkf0) == 240, "GCSDK::CJob::unkf0");
static_assert(offsetof(GCSDK::CJob, unkf8) == 248, "GCSDK::CJob::unkf8");
static_assert(offsetof(GCSDK::CJob, unk100) == 256, "GCSDK::CJob::unk100");
static_assert(offsetof(GCSDK::CJob, unk108) == 264, "GCSDK::CJob::unk108");
static_assert(offsetof(GCSDK::CJob, unk110) == 272, "GCSDK::CJob::unk110");
static_assert(offsetof(GCSDK::CJob, unk118) == 280, "GCSDK::CJob::unk118");
static_assert(offsetof(GCSDK::CJob, unk120) == 288, "GCSDK::CJob::unk120");
static_assert(offsetof(GCSDK::CJob, unk128) == 296, "GCSDK::CJob::unk128");
// src: RTTI GCSDK::CGCClientSharedObjectTypeCache, scalar deleting destructor FUN_b55330
GCSDK::CGCClientSharedObjectTypeCache::CGCClientSharedObjectTypeCache() {}
static_assert(sizeof(GCSDK::CGCClientSharedObjectTypeCache) == 56, "GCSDK::CGCClientSharedObjectTypeCache size");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk08) == 8, "GCSDK::CGCClientSharedObjectTypeCache::unk08");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk10) == 16, "GCSDK::CGCClientSharedObjectTypeCache::unk10");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk18) == 24, "GCSDK::CGCClientSharedObjectTypeCache::unk18");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk20) == 32, "GCSDK::CGCClientSharedObjectTypeCache::unk20");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk28) == 40, "GCSDK::CGCClientSharedObjectTypeCache::unk28");
static_assert(offsetof(GCSDK::CGCClientSharedObjectTypeCache, unk30) == 48, "GCSDK::CGCClientSharedObjectTypeCache::unk30");
// src: RTTI ConCommandBase, scalar deleting destructor FUN_bdb3b0
ConCommandBase::ConCommandBase() {}
static_assert(sizeof(ConCommandBase) == 48, "ConCommandBase size");
static_assert(offsetof(ConCommandBase, unk08) == 8, "ConCommandBase::unk08");
static_assert(offsetof(ConCommandBase, unk10) == 16, "ConCommandBase::unk10");
static_assert(offsetof(ConCommandBase, unk18) == 24, "ConCommandBase::unk18");
static_assert(offsetof(ConCommandBase, unk20) == 32, "ConCommandBase::unk20");
static_assert(offsetof(ConCommandBase, unk28) == 40, "ConCommandBase::unk28");
