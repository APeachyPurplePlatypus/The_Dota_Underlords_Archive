// src: RTTI CP4File scalar deleting destructor, shape K6 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
class CP4File { public: CP4File(); public: virtual ~CP4File() {}  CPurgeable m_M; uint64_t unk10; };
CP4File::CP4File() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CP4File) == 24, "CP4File size");
static_assert(offsetof(CP4File, m_M) == 8, "CP4File::m_M");
