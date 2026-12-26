// src: RTTI GCSDK::CWorkThread scalar deleting destructor (calls imported tier0 ~CThread)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
class __declspec(dllimport) CThread { public: virtual ~CThread(); uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; };
namespace GCSDK {
class CWorkThread : public CThread { public: CWorkThread(); uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; virtual ~CWorkThread() {} };
}
GCSDK::CWorkThread::CWorkThread() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CThread) == 96, "CThread size");
static_assert(sizeof(GCSDK::CWorkThread) == 168, "CWorkThread size");
