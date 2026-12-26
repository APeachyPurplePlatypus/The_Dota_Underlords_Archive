// src: client.dll:0x10beee0 (pointer to this function stored at +0x20 of the static CPhysSaveRestoreBlockHandler object
//      at client.dll:0x10beec0, vtable 0xe921c8 = RTTI .?AVCPhysSaveRestoreBlockHandler@@, right after its 0x18-byte save
//      queue heap at +0x08: the less function of the physics save queue).
// Shape and names of Source SDK physics_saverestore.cpp CPhysSaveRestoreBlockHandler::SaveQueueFunc: queued items are
// ordered by interface type, then by entity index of the owning entity. In the SDK it is a static member of
// CPhysSaveRestoreBlockHandler; the frozen phys_saverestore_handler.h does not declare it, so it is written at namespace
// scope here (same code, the mangled name differs).
// The entity indices are taken right operand first, as MSVC evaluates `left->entindex() > right->entindex()` with
// by-value index temporaries.
// Inline entity-handle lookup, client form (a): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"

// Physics save/restore queue entry header (Source SDK physics_saverestore.cpp PhysObjectHeader_t, fields up to hEntity).
struct PhysObjectHeader_t {
    int type;                      // +0x00 PhysInterfaceId_t
    CHandle<C_BaseEntity> hEntity; // +0x04
};

struct QueuedItem_t {
    PhysObjectHeader_t header; // +0x00
};

bool SaveQueueFunc(const QueuedItem_t& left, const QueuedItem_t& right)
{
    if (left.header.type == right.header.type)
    {
        EntIndex_t nRight = EntityFromHandle(right.header.hEntity)->GetEntityIndex();
        EntIndex_t nLeft = EntityFromHandle(left.header.hEntity)->GetEntityIndex();
        return nLeft.m_nValue > nRight.m_nValue;
    }

    return left.header.type > right.header.type;
}
