// src: RTTI .?AVCBaseEntity@@ slot 6 (server.dll:0x7d9390, 262 B, 3 chunks);
//      IFlattenedSerializers::RegisterChangeAccessorFieldPathIndex (slot 18, +0x90).
// Recipe: game area, 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/entity_class_init.h"
#include "source2/tier0_memalloc.h"
#include "source2/interfaces/iflattenedserializers.h"
#include "source2/saverestore_ops_p20.h"

extern void* g_pNetworkVarChainerSchemaToken; // src: server.dll:0x11180b0 guess: name

void CEntityInstance_Slot6(CEntityInstance* pEntity); // src: server.dll:0xb17be0; base CEntityInstance slot 6
void EntityThinkFunctionsChanged(CBaseEntity* pEntity); // src: server.dll:0x3a5ca0; guess: name

// src: guess - 0xf0-byte change accessor state constructed by server.dll:0x0b3e70 (fields from constructor stores)
struct CChangeAccessorData {
    CChangeAccessorData(); // src: server.dll:0x0b3e70

    uint32_t m_nFlags;              // +0x00 (initialized to 0x30000)
    uint32_t m_nReserved04;         // +0x04
    uint64_t m_nReserved08;         // +0x08
    void* m_pEntries;               // +0x10
    int32_t m_nEntryCount;          // +0x18
    int32_t m_nReserved1C;          // +0x1c
    void* m_pFixedListMem;          // +0x20
    int32_t m_nFixedListAlloc;      // +0x28 (4)
    uint32_t m_nFixedListGrow;      // +0x2c (0x80000000)
    uint64_t m_aFixedListInline[4]; // +0x30..+0x50
    uint64_t m_aChangeBlockA[8];    // +0x50..+0x90
    uint64_t m_pChangeTailA;        // +0x90
    uint64_t m_nReserved98;         // +0x98
    uint64_t m_aChangeBlockB[8];    // +0xa0..+0xe0
    uint64_t m_pChangeTailB;        // +0xe0
    uint64_t m_nReservedE8;         // +0xe8
};
static_assert(sizeof(CChangeAccessorData) == 0xf0, "CChangeAccessorData size");

static inline bool IsNetworkedEntity(const CBaseEntity* pEntity) {
    const CEntityIdentity* pIdentity = pEntity->m_pEntity;
    if ((pIdentity->m_flags & 0x800u) != 0)
        return ((pIdentity->m_flags >> 6) & 1u) != 0;
    return pEntity->GetRefEHandle().GetEntryIndex() < 0x4000u;
}

// server.dll:0x7d9390 (262 B, 3 chunks)
void CBaseEntity::EntSlot6() {
    CEntityInstance_Slot6(this);
    if (m_CBodyComponent)
        m_CBodyComponent->m_pSceneNode->v2(this);
    EntityThinkFunctionsChanged(this);
    CheckHasGamePhysicsSimulation();
    if (IsNetworkedEntity(this)) {
        CEntityClass* pClass = static_cast<CEntityClass*>(m_pEntity->m_pClass);
        CChangeAccessorData* pAccessor = reinterpret_cast<CChangeAccessorData*>(m_NetworkTransmitComponent.m_nField08);
        EntityClassInit::EntityClassSubPair_t serializer;
        serializer.m_pFirst = pClass->m_SubTableTail.m_pFirst;
        serializer.m_pSecond = pClass->m_SubTableTail.m_pSecond;
        if (!pAccessor) {
            pAccessor = new CChangeAccessorData();
            m_NetworkTransmitComponent.m_nField08 = reinterpret_cast<uint64_t>(pAccessor);
        }
        EnsureSchemaSystemReady();
        CSchemaClassBinding* pBinding = ResolveSchemaBinding(g_pNetworkVarChainerSchemaToken);
        g_pFlattenedSerializers->RegisterChangeAccessorFieldPathIndex(&serializer, pBinding, pAccessor, this);
    }
}
