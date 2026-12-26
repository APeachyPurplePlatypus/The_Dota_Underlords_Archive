// src: RTTI (.?AVCPhysicsPushedEntities@@ in server.dll);
//      Source SDK 2013 CPhysicsPushedEntities::SpeculativelyCheckPush.
// Reconstructed Source 2 server CPhysicsPushedEntities::SpeculativelyCheckPush (server.dll:0x8b41c0, 120 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

struct PhysicsPushedEntity_t {
    uint64_t m_aFields[27]; // sizeof 0xd8 (216 B)
};
static_assert(sizeof(PhysicsPushedEntity_t) == 0xd8, "PhysicsPushedEntity_t size");

class CPhysicsPushedEntities {
public:
    bool SpeculativelyCheckPush(PhysicsPushedEntity_t* pEntity, void* pReason, int nFlags, void* pOut); // server.dll:0x8b3720
    bool CheckAllPushedEntities(void* pReason); // server.dll:0x8b41c0 (guess: name from loop over m_rgPushedEntities)

    uint64_t m_aHead[4];                       // +0x00..+0x20
    int32_t m_nCount;                          // +0x20
    int32_t m_nReserved24;                     // +0x24
    PhysicsPushedEntity_t* m_pPushedEntities;  // +0x28
    uint64_t m_nAlloc;                         // +0x30
    int32_t m_nBlockerIndex;                   // +0x38
};
static_assert(offsetof(CPhysicsPushedEntities, m_nCount) == 0x20, "m_nCount");
static_assert(offsetof(CPhysicsPushedEntities, m_pPushedEntities) == 0x28, "m_pPushedEntities");
static_assert(offsetof(CPhysicsPushedEntities, m_nBlockerIndex) == 0x38, "m_nBlockerIndex");

// server.dll:0x8b41c0 (120 B)
bool CPhysicsPushedEntities::CheckAllPushedEntities(void* pReason) {
    m_nBlockerIndex = -1;
    for (int i = m_nCount - 1; i >= 0; --i) {
        if (!SpeculativelyCheckPush(&m_pPushedEntities[i], pReason, 0, nullptr)) {
            m_nBlockerIndex = i;
            return false;
        }
    }
    return true;
}
