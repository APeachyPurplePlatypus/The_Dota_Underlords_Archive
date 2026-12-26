// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI ?$CToolObjectFactory@VCEnvTimeOfDayPreviewer@@ (server.dll:0x3c0b20, client.dll:0x27f090)
#include <stddef.h>
#include <new>
class IMemAlloc { public: virtual void v0(); virtual void* Alloc(size_t n); };
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;
class IToolObject { public: virtual ~IToolObject(); };
class CEnvTimeOfDayPreviewer : public IToolObject {
public:
    explicit CEnvTimeOfDayPreviewer(void* pEntity);
    unsigned long long unk8[(0x660 - 8) / 8];
};
static_assert(sizeof(CEnvTimeOfDayPreviewer) == 0x660, "size");
inline void* operator new(size_t n, IMemAlloc* a) { return a->Alloc(n); }
template <class T> class CToolObjectFactory {
public:
    virtual IToolObject* Create(void* pEntity) {
        return new (g_pMemAlloc) T(pEntity);
    }
};
template class CToolObjectFactory<CEnvTimeOfDayPreviewer>;
