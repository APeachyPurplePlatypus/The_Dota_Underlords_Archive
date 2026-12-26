// src: RTTI + schema work/schemas/client.dll.json + .data -0x60 descriptor (1 clean global-scope ODR-free
//      legacy src=None client.dll 196 B ClassOpsDispatch row: 0x28ba00 CInfoTarget sizeof 0x4d8;
//      base ctor client.dll:0x7c41e0 C_BaseEntity; reads frozen client_entities.h read-only;
//      zero frozen-header edits, zero ODR).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <new>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"

inline void* __CRTDECL operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }

// Token-identical to client_class_ops_196.cpp:25 (src: RTTI .?AVC_GameEntity@@ mdisp=0x0)
class C_GameEntity {
public:
    virtual void* GetSchemaBinding() = 0;
    virtual ~C_GameEntity();
    uint8_t m_EntityInstanceState[0x30]; // RULE-EXCEPTION: filler-member, opaque CEntityInstance fields (+0x08..+0x38)
};
static_assert(sizeof(C_GameEntity) == 0x38, "C_GameEntity size");

namespace ClientClassOpsG10 {

enum ClassOp_t {
    CLASSOP_NEW = 2,
    CLASSOP_DELETE = 3,
    CLASSOP_PLACEMENT_NEW = 4,
    CLASSOP_DESTRUCT = 5,
    CLASSOP_RUN = 6,
};

class CClientBaseEntityBase : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    CClientBaseEntityBase();
    virtual void* GetSchemaBinding() override;
    virtual ~CClientBaseEntityBase() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    uint8_t m_BaseEntityBody[0x4d8 - 0x48]; // RULE-EXCEPTION: filler-member, opaque C_BaseEntity state (sizeof 0x4d8)
};
static_assert(sizeof(CClientBaseEntityBase) == 0x4d8, "CClientBaseEntityBase size");

template <typename T>
void* ClassOpsDispatch(int op, T* pObj) {
    switch (op) {
    case CLASSOP_NEW:
        return new T;
    case CLASSOP_DELETE:
        delete pObj;
        return reinterpret_cast<void*>(1);
    case CLASSOP_PLACEMENT_NEW:
        return ::new (pObj) T;
    case CLASSOP_DESTRUCT:
        pObj->~T();
        return reinterpret_cast<void*>(1);
    case CLASSOP_RUN:
        return pObj->GetSchemaBinding();
    }
    return nullptr;
}

} // namespace ClientClassOpsG10

class CInfoTarget : public ClientClassOpsG10::CClientBaseEntityBase {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline CInfoTarget() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CInfoTarget() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(CInfoTarget) == 0x4d8, "CInfoTarget size");

template void* ClientClassOpsG10::ClassOpsDispatch<CInfoTarget>(int, CInfoTarget*); // client.dll:0x28ba00 (196 B)
