// src: RTTI CDACGameManager (host.dll:0x1c0c00, lazily created cached sub-object accessor #11, FUN_001c5200 constructs it)
#include <stdint.h>
#include <stddef.h>
struct IMemAlloc { virtual void f0(); virtual void* Alloc(size_t n); };
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
struct CSrc;
struct CHolder { CSrc* m_p; };
struct CObj { void* a; void* b; void* c; };
CObj* ConstructObj(CSrc* src, CObj* mem);
struct CCache { CObj* m_slot[16]; };
class CDACGameManager {
public:
    char unk0[0x68];
    CCache* m_pCache;
    CHolder* m_pHolder[16];
    CObj* GetObj11();
};
static_assert(__builtin_offsetof(CDACGameManager, m_pCache) == 0x68, "layout");
static_assert(__builtin_offsetof(CDACGameManager, m_pHolder) == 0x70, "layout");
CObj* CDACGameManager::GetObj11() {
    CObj** slot = &m_pCache->m_slot[11];
    if (!*slot) {
        CHolder* h = m_pHolder[11];
        CSrc* s = h ? h->m_p : 0;
        CObj* mem = (CObj*)g_pMemAlloc->Alloc(0x18);
        CObj* p = 0;
        if (mem) p = ConstructObj(s, mem);
        *slot = p;
    }
    return *slot;
}
